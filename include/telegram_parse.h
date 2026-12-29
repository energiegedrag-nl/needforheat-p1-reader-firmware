#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * From a P1 telegram to values. No hardware needed: tested on the host in test/host/telegram_parse_test.cpp.
 */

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
#define P1_ERROR_NO_DATA 9
#define P1_ERROR_NO_TELEGRAM 10
#define P1_ERROR_CRC 11

// Constant to indicate P1 port parameters unknown
#define P1_UNKNOWN -1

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

void initializeP1Data(P1Data *data);
int p1StringToStruct(const char *p1String, bool dsmr2or3, P1Data *p1Struct);

/** Short name of an error above, for the server. */
const char *p1ProblemName(int problem);

/**
 * Data sent as 7 bits with even parity (7E1) but read as 8 bits: the parity is in the highest bit. Both take 10 bits per
 * character, so the data can be repaired afterwards. Returns whether it was such data; then the parity bits are removed.
 * One source says that some Landis+Gyr meters (E360) send this way at 115200 b/s; not seen by us yet.
 */
bool telegram_strip_parity(uint8_t *data, size_t length);

#ifdef __cplusplus
}
#endif
