#include "abr.h"
#include "P1Config.h"
#include <esp_rom_gpio.h>

#define INPUT_PIN P1_RX_GPIO
#define bufferSize 20
#define DETECTION_TIME_US (12 * 1000000LL) // DSMR 2 to 4 meters send every 10 seconds, whenever the request starts

static int32_t currentBaudrate_b_s_1 = 0;       // Initialize to a default value
static bool initializedCurrentBaudrate_b_s_1 = false;

static int32_t s_flankInterval__us = 0; // the shortest one in the last detection; 0: none

int32_t getFlankInterval__us()
{
    return s_flankInterval__us;
}

// Times (int64_t, us) of the falling edges on the P1 line. Made once and kept: the interrupt handler may still be running
// on the other core when a detection ends.
static QueueHandle_t flankQueue = NULL;

static void IRAM_ATTR gpio_interrupt_handler(void *args)
{
    int64_t flankTime__us = esp_timer_get_time();
    xQueueSendFromISR(flankQueue, &flankTime__us, NULL);
}

// gets baudrate to use from nvs
int32_t getBaudrate__b_s_1()
{
    if (!initializedCurrentBaudrate_b_s_1) {
        // Get baudrate from NVS and store it in RAM
        nvs_handle_t nvsStorage;
        esp_err_t err;
        currentBaudrate_b_s_1 = P1_UNKNOWN;
        err = nvs_open("storage", NVS_READWRITE, &nvsStorage);
        if (err != ESP_OK) {
            ESP_LOGD("NVS","Error (%s) opening NVS handle!\n", esp_err_to_name(err));
        } else {
            ESP_LOGD("NVS","Opened");

            ESP_LOGD("NVS","Reading %s value from NVS ... ", NVS_KEY_BAUDRATE);

            err = nvs_get_i32(nvsStorage, NVS_KEY_BAUDRATE, &currentBaudrate_b_s_1);
            switch (err) {
                case ESP_OK:
                    ESP_LOGD("NVS","Done\n");
                    ESP_LOGD("NVS","%s value read: %" PRId32 "\n", NVS_KEY_BAUDRATE, currentBaudrate_b_s_1);
                    break;
                case ESP_ERR_NVS_NOT_FOUND:
                    ESP_LOGD("NVS","%s value is not initialized yet!\n", NVS_KEY_BAUDRATE);
                    currentBaudrate_b_s_1 = P1_UNKNOWN;
                    break;
                default :
                ESP_LOGD("NVS","Error (%s) reading!\n", esp_err_to_name(err));
            }
        
            // Close
            nvs_close(nvsStorage);
        }
        // Set the flag to indicate baudrate has been initialized from NVS
        initializedCurrentBaudrate_b_s_1 = true;
    } 
    return currentBaudrate_b_s_1;
}

// detects baudrate 
int32_t detectBaudrate__b_s_1()
{    
    s_flankInterval__us = 0;
    if (!abrInit())
    {
        return P1_UNKNOWN;
    }
    //DRQ pin has inverter to pull up to 5V, which makes it active low:      
    gpio_set_level(PIN_DRQ, DRQ_ON);
    //measure the baudrate

    int64_t bitFlankTimestamps__us[bufferSize + 1]; // [0]: the start; [1] to [bufferSize]: the flanks
    int32_t bitFlankInterval__us = 0;
    int32_t smallestBitFlankInterval__us = 0;
    int32_t baudrate__b_s_1 = P1_UNKNOWN;

    bitFlankTimestamps__us[0] = esp_timer_get_time();
    ESP_LOGI("detectBaudrate__b_s_1", "Started timer %.6f since boot", bitFlankTimestamps__us[0]/1e6);
    gpio_set_direction(INPUT_PIN, GPIO_MODE_INPUT);

    int detected = 0;

    ESP_LOGI("detectBaudrate__b_s_1", "detecting bit flanks...");

    while (detected < bufferSize && (esp_timer_get_time() < (DETECTION_TIME_US + bitFlankTimestamps__us[0])))
    {
        int64_t flankTime__us;
        if (xQueueReceive(flankQueue, &flankTime__us, 1))
        {
            detected++;
            bitFlankTimestamps__us[detected] = flankTime__us;
        }
    }
    abrStop();


    if(detected > 10)
    {
        smallestBitFlankInterval__us = INT32_MAX; // not the time from the start to the first flank: that says nothing
        for (uint8_t i = 1; i < detected; i++)
        {
            bitFlankInterval__us = bitFlankTimestamps__us[i+1]-bitFlankTimestamps__us[i];
            ESP_LOGI("detectBaudrate__b_s_1", "Bit flank interval found: %d us", bitFlankInterval__us);
            if(bitFlankInterval__us < smallestBitFlankInterval__us)
            {
                smallestBitFlankInterval__us = bitFlankInterval__us;
            }
        }

        ESP_LOGI("detectBaudrate__b_s_1", "Smallest bit flank interval found: %d us", smallestBitFlankInterval__us);
        
        s_flankInterval__us = smallestBitFlankInterval__us;
        int32_t candidateBaudRates__b_s_1[3] = {9600, 115200, 0}; // must be 0-terminated!
        baudrate__b_s_1 = findNearestBaudRate__b_s_1(candidateBaudRates__b_s_1, smallestBitFlankInterval__us);
        ESP_LOGI("detectBaudrate__b_s_1", "Baudrate found: %d b/s", baudrate__b_s_1);

    }
    else
    {
        ESP_LOGI("detectBaudrate__b_s_1", "No baudrate detected until %.6f s since timer start", (esp_timer_get_time()-bitFlankTimestamps__us[0])/1e6);
    }

    //Write DRQ pin low again (otherwise P1 port keeps transmitting every second);
    gpio_set_level(PIN_DRQ, DRQ_OFF);

    return baudrate__b_s_1;
}

bool abrInit()
{
    if (flankQueue == NULL)
    {
        flankQueue = xQueueCreate(bufferSize, sizeof(int64_t));
        if (flankQueue == NULL)
        {
            ESP_LOGE("abrInit", "No memory for the queue: no baudrate detection");
            return false;
        }
    }
    xQueueReset(flankQueue);

    esp_rom_gpio_pad_select_gpio(INPUT_PIN);
    gpio_set_direction(INPUT_PIN, GPIO_MODE_INPUT);
    gpio_pulldown_en(INPUT_PIN);
    gpio_pullup_dis(INPUT_PIN);
    gpio_set_intr_type(INPUT_PIN, GPIO_INTR_NEGEDGE);

    //gpio_install_isr_service(0);
    gpio_isr_handler_add(INPUT_PIN, gpio_interrupt_handler, (void *)INPUT_PIN);
    gpio_intr_enable(INPUT_PIN);
    return true;
}

/**
 * Stop the interrupt on the P1 line. Left on, every falling edge kept interrupting the CPU for the rest of the time the
 * device was on: tens of thousands per second while a telegram comes in, and more on a line that floats or picks up noise.
 */
void abrStop()
{
    gpio_intr_disable(INPUT_PIN);
    gpio_set_intr_type(INPUT_PIN, GPIO_INTR_DISABLE);
    gpio_isr_handler_remove(INPUT_PIN);
}

int32_t calculateBitInterval__us(int32_t baudrate__b_s_1)
{
    return 1e6 / baudrate__b_s_1;
}

// candidateBaudRates__b_s_1 must be 0-terminated!
int32_t findNearestBaudRate__b_s_1(int32_t * candidateBaudRates__b_s_1, int32_t smallestBitFlankInterval__us)
{

    int32_t nearest__b_s_1 = candidateBaudRates__b_s_1[0];
    int smallestDifference__us = (smallestBitFlankInterval__us - calculateBitInterval__us(candidateBaudRates__b_s_1[0]));
    if(smallestDifference__us < 0) {
        smallestDifference__us = smallestDifference__us * -1;
    }
    ESP_LOGI("Baudrate", "%d b/s", candidateBaudRates__b_s_1[0]);
    ESP_LOGI("Difference", "%d us\n", smallestDifference__us);

    for (uint8_t i = 1; candidateBaudRates__b_s_1[i] != 0 ; i++)
    {
        int difference__us = (smallestBitFlankInterval__us - calculateBitInterval__us(candidateBaudRates__b_s_1[i]));
        if(difference__us < 0) {
            difference__us = difference__us * -1;
        }
        ESP_LOGI("Baudrate", "%d b/s", candidateBaudRates__b_s_1[i]);
        ESP_LOGI("Difference", "%d us\n", difference__us);
        if (difference__us < smallestDifference__us)
        {
            nearest__b_s_1 = candidateBaudRates__b_s_1[i];
            smallestDifference__us = difference__us;
        }
    }
    ESP_LOGI("Nearest baudrate:", "%d b/s", nearest__b_s_1);
    return nearest__b_s_1;
}

// stores baudrate__b_s_1 (removes the variable when baudrate__b_s_1 == P1_UNKNOWN)
// only performs writes on nvs if the information to be stored is different from what is aloready stored
// sets the UART config for the P1 port according to the baudrate__b_s_1
void setBaudrate__b_s_1(int32_t baudrate__b_s_1)
{

    // store currentBaudrate_b_s_1 in nvs if different from stored
    int32_t baudrate_stored__b_s_1 = getBaudrate__b_s_1();
    ESP_LOGI("P1", "P1 baudrate stored: %d; new: %d", baudrate_stored__b_s_1, baudrate__b_s_1);
    if(baudrate__b_s_1 != baudrate_stored__b_s_1)
    {
        // write value to nvs
        nvs_handle_t nvsStorage;
        esp_err_t err;
        err = nvs_open("storage", NVS_READWRITE, &nvsStorage);
        if (err != ESP_OK) {
            ESP_LOGD("NVS","Error (%s) opening NVS handle!\n", esp_err_to_name(err));
        } else {
            ESP_LOGD("NVS","Opened");

            // The new value, not the current one: after "unknown" the detected baudrate was erased instead of stored, so
            // every start detected it again.
            if(baudrate__b_s_1 == P1_UNKNOWN)
            {
                err = nvs_erase_key(nvsStorage, NVS_KEY_BAUDRATE);
                ESP_LOGD("NVS","The value %s is removed from nvs\n", NVS_KEY_BAUDRATE);
            }
            else
            {
                err = nvs_set_i32(nvsStorage, NVS_KEY_BAUDRATE, baudrate__b_s_1);                 
                ESP_LOGD("NVS","For key %s value %" PRId32 " is stored in nvs\n", NVS_KEY_BAUDRATE, baudrate__b_s_1);
            }

            // Commit written value.
            // After setting any values, nvs_commit() must be called to ensure changes are written
            // to flash storage. Implementations may write to storage at other times,
            // but this is not guaranteed.
            ESP_LOGD("NVS", "Committing updates in NVS ... ");
            err = nvs_commit(nvsStorage);
        }
        // Close
        nvs_close(nvsStorage);
    }

    // Update the RAM value
    currentBaudrate_b_s_1 = baudrate__b_s_1;
    // Set the flag to indicate baudrate has been initialized in RAM
    initializedCurrentBaudrate_b_s_1 = true;
    // set the UART config for the P1 port according to the currentBaudrate_b_s_1
    switch (currentBaudrate_b_s_1) {
        case 9600:
            ESP_LOGI("UART_SETUP", "Setting UART config based on baudrate: %d b/s", (currentBaudrate_b_s_1));
            setP1UARTConfigDSMR2or3();
            break;
        case 115200:
            ESP_LOGI("UART_SETUP", "Setting UART config based on baudrate: %d b/s", (currentBaudrate_b_s_1));
            setP1UARTConfigDSMR4or5();
            break;
        case P1_UNKNOWN:
            ESP_LOGD("UART_SETUP", "P1 baudrate unknown; setting UART to safest mode for detection");
            setP1UARTConfigDSMR4or5();
            break;
        default:
            ESP_LOGE("UART_SETUP", "No P1 UART config available for this baudrate.");
    }

}