#ifndef _P1CONFIG_H
#define _P1CONFIG_H


#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus
/**
 * --------LIBRARIES--------
 */
#include <stdbool.h>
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
#include "telegram_parse.h"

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


#define NVS_KEY_BAUDRATE "P1baudrate"
#define NVS_KEY_ISATLEASTDSMR5 "isAtLeastDSMR5"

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
void printP1Error(int errorType);
P1Data p1Read();

/** What happened in the last p1Read(), to find out afterwards why a meter could not be read. */
typedef struct P1ReadReport {
    int problem;                 // P1_READ_OK or P1_ERROR_...
    size_t receivedBytes;        // also when they were no telegram
    int32_t flankInterval__us;   // shortest time between two falling edges (2 bits), 0 when not measured: 17 is 115200 b/s, 208 is 9600 b/s
    int32_t baudrate__b_s_1;     // used for reading; P1_UNKNOWN when none was detected
    bool parityStripped;         // 7E1 at 115200 b/s, see telegram_strip_parity()
} P1ReadReport;
const P1ReadReport *p1LastReport(void);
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