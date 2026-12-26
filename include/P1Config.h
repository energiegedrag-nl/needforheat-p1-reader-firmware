#ifndef _P1CONFIG_H
#define _P1CONFIG_H


#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus
/**
 * --------LIBRARIES--------
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/event_groups.h>
#include <esp_system.h>
#include <esp_log.h>
#include <nvs_flash.h>
#include <nvs.h>
#include <esp_wifi.h>
#include <driver/uart.h>
#include <driver/gpio.h>
#include <esp_now.h>
#include <esp_err.h>

 /**
  * --------DEFINES--------
  */
#define P1CONFIG_VERSION "V1.0.0"
#define STR_HELPER(x) #x
#define STR(x) STR_HELPER(x)
#pragma message "Using P1Config version "  STR(P1CONFIG_VERSION)

  //Pin definitions:
#ifdef NFH_BOARD_P1BASE_V3
// M5Stack CoreInk with NeedForHeat P1-BASE v3 (see needforheat-p1-base-hardware, docs/design-v3.md)
#define P1_RX_GPIO GPIO_NUM_13           // P1 data after the Schmitt trigger: NOT inverted
#define P1_TX_GPIO UART_PIN_NO_CHANGE
#define P1_RX_INVERTED 0
#define PIN_DRQ GPIO_NUM_26              // data request: high = request (pull-down on the BASE)
#define DRQ_ON 1
#define DRQ_OFF 0
#define P1_HAS_LEDS 0                    // the BASE has hardware LEDs; no GPIO LEDs
#define OUTPUT_BITMASK ((1ULL << PIN_DRQ))
#define INPUT_BITMASK 0ULL
#else
// twomes-p1-gateway-hardware
#define BUTTON_GPIO12_SW3 GPIO_NUM_12
#define RED_LED_D1_ERROR GPIO_NUM_13
#define GREEN_LED_D2_STATUS GPIO_NUM_14
#define P1_RX_GPIO GPIO_NUM_16
#define P1_TX_GPIO GPIO_NUM_17
#define P1_RX_INVERTED 1
#define PIN_DRQ GPIO_NUM_17              // DRQ pin has an inverter to pull up to 5 V: active low
#define DRQ_ON 0
#define DRQ_OFF 1
#define P1_HAS_LEDS 1
#define OUTPUT_BITMASK ((1ULL << RED_LED_D1_ERROR) | (1ULL << GREEN_LED_D2_STATUS) | (1ULL << PIN_DRQ))
#define INPUT_BITMASK ((1ULL << BUTTON_GPIO12_SW3))
#endif

//UART defines
#define P1_BUFFER_SIZE 10240
#define P1_MESSAGE_SIZE 2048
#define P1PORT_UART_NUM UART_NUM_2


//Error types for P1 data reading:
#define P1_READ_OK 0
#define P1_ERROR_DSMR_NOT_FOUND 1
#define P1_ERROR_ELECUSEDT1_NOT_FOUND 2
#define P1_ERROR_ELECUSEDT2_NOT_FOUND 3
#define P1_ERROR_ELECRETURNT1_NOT_FOUND 4
#define P1_ERROR_ELECRETURNT2_NOT_FOUND 5
#define P1_ERROR_GAS_READING_NOT_FOUND 6
#define P1_ERROR_ELEC_TIMESTAMP_NOT_FOUND 7
#define P1_ERROR_METER_CODE_NOT_FOUND 8

// Constant to indicate P1 port parameters unknown
#define P1_UNKNOWN -1
#define NVS_KEY_BAUDRATE "P1baudrate"
#define NVS_KEY_ISATLEASTDSMR5 "isAtLeastDSMR5"

//Struct for holding the P1 Data:
typedef struct P1Data {
    float dsmrVersion;         // DSMR version (x.y, where x is the major version and y is the first minor verrion after the decimal point)
    double e_use_lo_cum__kWh;  // Electrical Energy used against Tariff 1 [kWh]
    double e_use_hi_cum__kWh;  // Electrical Energy used against Tariff 2 [kWh]
    double e_ret_lo_cum__kWh;  // Electrical Returned against Tariff 1 [kWh]
    double e_ret_hi_cum__kWh;  // Electrical Returned against Tariff 2 [kWh]
    char dsmrTimestamp_e[14];  // DSMR timestamp string for the electricity meter readings [14 positions needed for YYMMDDhhmmssX string and '\0' terminator]
    double g_use_cum__m3;      // Gas meter reading [m3]
    char dsmrTimestamp_g[14];  // DSMR timestamp string for gas meter reading [14 positions needed for YYMMDDhhmmssX or YYMMDDhhmmss string and '\0' terminator]
    char meter_code__hex[11];  // hex-encoded meter code string [11 positions needed for 5 characters * 2 hex characters per character and '\0' terminator]
    double e_use__kW;          // Actual power delivered to the home, OBIS 1-0:1.7.0 [kW]; P1_UNKNOWN when absent (screen only, not uploaded)
    double e_ret__kW;          // Actual power returned by the home, OBIS 1-0:2.7.0 [kW]; P1_UNKNOWN when absent (screen only, not uploaded)
    int64_t arrival_us;        // esp_timer time at which the telegram started to come in; 0 when unknown
} P1Data;


/** ====== GLOBAL VARIABLES ============== */

/**
 *  ========== FUNCTIONS ================
 */

void initP1UART();
void setP1UARTConfigDSMR4or5();
void setP1UARTConfigDSMR2or3();
void initGPIO_P1();


//P1 port read and parsing

unsigned int CRC16(unsigned int crc, unsigned char *buf, int len);
int p1StringToStruct(const char *p1String, P1Data *p1Struct);
void printP1Error(int errorType);
P1Data p1Read();
void p1ListenStart();
size_t p1ListenBytes();
void p1ListenStop();
int8_t getIsAtLeastDSMR5();
void setIsAtLeastDSMR5(int8_t dsmrVersion);


//JSON
void printP1Data(P1Data *data);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif //ifndef _P1CONFIG_H