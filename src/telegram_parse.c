#include "telegram_parse.h"

#include <stdio.h>
#include <string.h>
#include <esp_log.h>

static int extractValue(const char *p1String, const char *pattern, void *valuePtr) {
    // Find the first occurrence of '%' character in the pattern
    char *firstPercent = strchr(pattern, '%');
    
    // Calculate the length until the first '%' character
    size_t shortenedPatternLength = firstPercent ? (size_t)(firstPercent - pattern) : strlen(pattern);

    // Create a shortened pattern based on the calculated length
    char shortenedPattern[shortenedPatternLength + 1];
    snprintf(shortenedPattern, sizeof(shortenedPattern), "%.*s", (int)shortenedPatternLength, pattern);
    
    char *pos = strstr(p1String, shortenedPattern);
    if (pos == NULL || sscanf(pos, pattern, valuePtr) != 1) {
        ESP_LOGE("pattern value not found", "pattern: %s, in p1String: %s", pattern, p1String);
        return -1; // Value not found or couldn't be parsed
    }
    return 1; // Success
}

static int extract2Values(const char *p1String, const char *pattern, void *valuePtr1, void *valuePtr2) {
    // Find the first occurrence of '%' character in the pattern
    char *firstPercent = strchr(pattern, '%');
    
    // Calculate the length until the first '%' character
    size_t shortenedPatternLength = firstPercent ? (size_t)(firstPercent - pattern) : strlen(pattern);

    // Create a shortened pattern based on the calculated length
    char shortenedPattern[shortenedPatternLength + 1];
    snprintf(shortenedPattern, sizeof(shortenedPattern), "%.*s", (int)shortenedPatternLength, pattern);

    char *pos = strstr(p1String, shortenedPattern);
    if (pos == NULL || sscanf(pos, pattern, valuePtr1, valuePtr2) != 2) {
        ESP_LOGE("pattern values not found", "pattern: %s, in p1String: %s", pattern, p1String);
        return -1; // Values not found or couldn't be parsed
    }
    return 2; // Success
}

static int extract3Values(const char *p1String, const char *pattern, void *valuePtr1, void *valuePtr2, void *valuePtr3) {
    // Find the first occurrence of '%' character in the pattern
    char *firstPercent = strchr(pattern, '%');
    
    // Calculate the length until the first '%' character
    size_t shortenedPatternLength = firstPercent ? (size_t)(firstPercent - pattern) : strlen(pattern);

    // Create a shortened pattern based on the calculated length
    char shortenedPattern[shortenedPatternLength + 1];
    snprintf(shortenedPattern, sizeof(shortenedPattern), "%.*s", (int)shortenedPatternLength, pattern);

    char *pos = strstr(p1String, shortenedPattern);
    if (pos == NULL || sscanf(pos, pattern, valuePtr1, valuePtr2, valuePtr3) != 3) {
        ESP_LOGE("pattern values not found", "pattern: %s, in p1String: %s", pattern, p1String);
        return -1; // Values not found or couldn't be parsed
    }
    return 3; // Success
}

void initializeP1Data(P1Data* data) {
    ESP_LOGD("initializeP1Data", "started");
    // Set numeric fields to "unknown" value
    data->dsmrVersion = P1_UNKNOWN;
    data->e_use_lo_cum__kWh = P1_UNKNOWN;
    data->e_use_hi_cum__kWh = P1_UNKNOWN;
    data->e_ret_lo_cum__kWh = P1_UNKNOWN;
    data->e_ret_hi_cum__kWh = P1_UNKNOWN;
    data->g_use_cum__m3 = P1_UNKNOWN;
    data->e_use__kW = P1_UNKNOWN;
    data->e_ret__kW = P1_UNKNOWN;
    data->arrival_us = 0;
    ESP_LOGD("initializeP1Data", "numbers done");

    // Set character arrays to an empty string value
    data->dsmrTimestamp_e[0] = '\0';
    data->dsmrTimestamp_g[0] = '\0';
    data->meter_code__hex[0] = '\0';
    ESP_LOGD("initializeP1Data", "strings done");
}

/**
 * @brief Convert data read from P1 port into the struct
 *
 * @param p1String String received from the P1 port
 * @param dsmr2or3 the telegram came in at 9600 b/s: DSMR 2 or 3, which do not state their version
 * @param p1Struct pointer to struct to save the data in
 *
 * @return Success (0) or error for missing datatype for error-check
 *
 */
int p1StringToStruct(const char *p1String, bool dsmr2or3, P1Data *p1Struct) {
    //Use strstr() from string library to find OBIS references to datatypes of P1 message
    //See https://www.netbeheernederland.nl/_upload/Files/Slimme_meter_15_a727fce1f1.pdf at page 20 for definitions:

    //strstr() returns null when string is not found, can be used to check for errors

    //REVIEW: should packaging into struct be omitted and directly package into JSON format?ol

    unsigned int n;

    //Actual power (optional, for the screen only): OBIS 1-0:1.7.0 and 1-0:2.7.0; no error when absent
    p1Struct->e_use__kW = P1_UNKNOWN;
    p1Struct->e_ret__kW = P1_UNKNOWN;
    const char *pos_power = strstr(p1String, "1-0:1.7.0(");
    if (pos_power == NULL || sscanf(pos_power, "1-0:1.7.0(%lf", &p1Struct->e_use__kW) != 1) {
        p1Struct->e_use__kW = P1_UNKNOWN;
    }
    pos_power = strstr(p1String, "1-0:2.7.0(");
    if (pos_power == NULL || sscanf(pos_power, "1-0:2.7.0(%lf", &p1Struct->e_ret__kW) != 1) {
        p1Struct->e_ret__kW = P1_UNKNOWN;
    }

    //DSMR version: OBIS reference 1-3:0.2.8
    if (dsmr2or3) {
        ESP_LOGI("baudrate", "9600");

        // For DSMR 2 and DSMR 3 smart meters, the DSMR version is not specified in the telegram, but it can be derived from start of telegram: 
        // DSMR2 starts with '/XXX3', according to
        // - http://77.161.176.191/domoticx/handleidingen/p1-poort/P1%20Companion%20Standard%20DSMR%20v2.1%20%282008-02-04%29%20EnergieNed.7z, p.5
        // - http://77.161.176.191/domoticx/handleidingen/p1-poort/P1%20Companion%20Standard%20DSMR%20v2.2%20%282008-04-18%29%20Enbin.7z, p.10
        // - http://77.161.176.191/domoticx/handleidingen/p1-poort/P1%20Companion%20Standard%20DSMR%20v2.31%20%282009-01-08%29%20Netbeheer%20Nederland.7z, p.10
        // DSMR3 starts with '/XXX5', according to
        // - http://77.161.176.191/domoticx/handleidingen/p1-poort/P1%20Companion%20Standard%20DSMR%20v3.0%20%282010-03-24%29%20Netbeheer%20Nederland.7z, p.10
        // where 'XXX' are three arbitrary characters  
        if (p1String[4] == '3') {
            p1Struct->dsmrVersion = 2.2; // we have no way of knowing whether it's 2.1 or 2.2; we assume 2.2
        } else if (p1String[4] == '5') {
            p1Struct->dsmrVersion = 3.0;
        } else {
            ESP_LOGE("XXXZ dsmr version detection", "p1String: %s", p1String);
            ESP_LOGE("XXXZ dsmr version detection", "p1String[4]: %c", p1String[4]);
            ESP_LOGE("XXXZ dsmr version detection", "p1String[4] neither '3' nor '5'");
            return P1_ERROR_DSMR_NOT_FOUND;
        }
    } else {
        ESP_LOGI("baudrate", "115200");
        // For smart meters with version DSMR 4 and up, the DSMR version should be specified in the telegram 
        unsigned int versionInt;
        if (extractValue(p1String, "1-3:0.2.8(%2u)", &versionInt) != 1) {
            p1Struct->dsmrVersion = P1_UNKNOWN;
            ESP_LOGE("OBIS 1-3:0.2.8(dd) dsmr version detection", "p1String: %s", p1String);
            ESP_LOGE("OBIS 1-3:0.2.8(dd) dsmr version detection", "p1String[4]: %c", p1String[4]);
            return P1_ERROR_DSMR_NOT_FOUND;
        } else {
            p1Struct->dsmrVersion = (float)versionInt / 10.0;
        }
    }

    //elecUsedT1 OBIS reference: 1-0:1.8.1; specification states fixed 3 decimal float:
    if (extractValue(p1String, "1-0:1.8.1(%lf*kWh)", &(p1Struct->e_use_lo_cum__kWh)) != 1) {
        return P1_ERROR_ELECUSEDT1_NOT_FOUND; // elecUsedT1 value not found
    }

    //elecUsedT2 OBIS reference: 1-0:1.8.2
    if (extractValue(p1String, "1-0:1.8.2(%lf*kWh)", &p1Struct->e_use_hi_cum__kWh) != 1) {
        return P1_ERROR_ELECUSEDT2_NOT_FOUND;
    }

    //elecReturnT1 OBIS reference: 1-0:2.8.1
    if (extractValue(p1String, "1-0:2.8.1(%lf", &p1Struct->e_ret_lo_cum__kWh) != 1) {
        return P1_ERROR_ELECRETURNT1_NOT_FOUND; // Failed to read elecDeliveredT1 value
    }

    //elecReturnT2 OBIS reference 1-0:2.8.2
    if (extractValue(p1String, "1-0:2.8.2(%lf", &p1Struct->e_ret_hi_cum__kWh) != 1) {
        return P1_ERROR_ELECRETURNT2_NOT_FOUND; // Failed to read elecDeliveredT2 value
    }    

    if (p1Struct->dsmrVersion < 3.0) {
        //DSMR2 smart meters
        ESP_LOGI("DSMR", "version 2");

        //meter code OBIS: 0-0:42.0.0 
        if (extractValue(p1String, "0-0:42.0.0(%10s", p1Struct->meter_code__hex) != 1) {
            return P1_ERROR_METER_CODE_NOT_FOUND;
        }
        else {
            p1Struct->meter_code__hex[10] = '\0'; //add a zero terminator at the end to read as string
        }

        if (extract3Values(p1String,"7-0:23.%u.0(%12s)(%lf)", &n, p1Struct->dsmrTimestamp_g, &p1Struct->g_use_cum__m3) !=3) {;
            return P1_ERROR_GAS_READING_NOT_FOUND;
        }
        else {
            p1Struct->dsmrTimestamp_g[12] = 0; //Add a null terminator to print it as a string
        }

    } else if (p1Struct->dsmrVersion < 4.0) {
        //DSMR3 smart meters
        ESP_LOGI("DSMR", "version 3");

        //meter code OBIS: 0-0:96.1.1
        if (extractValue(p1String, "0-0:96.1.1(%10s", p1Struct->meter_code__hex) != 1) {
            return P1_ERROR_METER_CODE_NOT_FOUND;
        }
        else {
            p1Struct->meter_code__hex[10] = '\0'; //add a zero terminator at the end to read as string
        }

        //Gas reading OBIS: 0-n:24.3.0 //n can vary depending on which channel it is installed
        if (extractValue(p1String, ":24.3.0(%12s)", p1Struct->dsmrTimestamp_g) !=1) {
            return P1_ERROR_GAS_READING_NOT_FOUND;
        } else {
            p1Struct->dsmrTimestamp_g[12] = '\0'; //add a zero terminator at the end to read as string
        }
        
        char *pos_g_use_cum__m3 = strstr(p1String, ":24.2.1)(m3)");
        if (pos_g_use_cum__m3 != NULL) {
            // Move past ":24.2.1)(m3)"
            pos_g_use_cum__m3 += strlen(":24.2.1)(m3)");
            
            // Skip any following CR LF characters
            while (*pos_g_use_cum__m3 == '\r' || *pos_g_use_cum__m3 == '\n') {
                pos_g_use_cum__m3++;
            }
            
            if (extractValue(pos_g_use_cum__m3, "(%lf)", &p1Struct->g_use_cum__m3) != 1) {
                return P1_ERROR_GAS_READING_NOT_FOUND;
            }
        } else { 
            // Handle case when ":24.2.1)(m3)" is not found
            return P1_ERROR_GAS_READING_NOT_FOUND;
        
        }


    } else {
        // DSMR4 or newer smart meters
        ESP_LOGI("DSMR", "version 4 or newer");

        //meter code OBIS: 0-0:96.1.1
        if (extractValue(p1String, "0-0:96.1.1(%10s", p1Struct->meter_code__hex) != 1) {
            return P1_ERROR_METER_CODE_NOT_FOUND;
        }
        else {
            p1Struct->meter_code__hex[10] = '\0'; //add a zero terminator at the end to read as string
        }

        //elec Timestamp OBIS reference 
        if (extractValue(p1String, "0-0:1.0.0(%13s)", p1Struct->dsmrTimestamp_e) != 1) {
            return P1_ERROR_ELEC_TIMESTAMP_NOT_FOUND;
        }
        else {
            p1Struct->dsmrTimestamp_e[13] = '\0'; //add a zero terminator at the end to read as string
        }

        //Gas reading OBIS: 0-n:24.2.1 //n can vary depending on which channel it is installed
        if (extract2Values(p1String,":24.2.1(%13s)(%lf)", p1Struct->dsmrTimestamp_g, &p1Struct->g_use_cum__m3) != 2) {;
            return P1_ERROR_GAS_READING_NOT_FOUND;
        }
        else {
            p1Struct->dsmrTimestamp_g[13] = 0; //Add a null terminator to print it as a string
        }

    }

    //If none of the statements reached an "else" all measurements were read correctly!
    return P1_READ_OK;
}

const char *p1ProblemName(int problem)
{
    switch (problem)
    {
    case P1_READ_OK: return "ok";
    case P1_ERROR_DSMR_NOT_FOUND: return "no DSMR version";
    case P1_ERROR_ELECUSEDT1_NOT_FOUND: return "no 1.8.1";
    case P1_ERROR_ELECUSEDT2_NOT_FOUND: return "no 1.8.2";
    case P1_ERROR_ELECRETURNT1_NOT_FOUND: return "no 2.8.1";
    case P1_ERROR_ELECRETURNT2_NOT_FOUND: return "no 2.8.2";
    case P1_ERROR_GAS_READING_NOT_FOUND: return "no gas";
    case P1_ERROR_ELEC_TIMESTAMP_NOT_FOUND: return "no meter time";
    case P1_ERROR_METER_CODE_NOT_FOUND: return "no meter code";
    case P1_ERROR_NO_DATA: return "no data";
    case P1_ERROR_NO_TELEGRAM: return "no telegram";
    case P1_ERROR_CRC: return "wrong CRC";
    default: return "unknown";
    }
}

bool telegram_strip_parity(uint8_t *data, size_t length)
{
    size_t even = 0, high = 0;
    for (size_t i = 0; i < length; i++)
    {
        uint8_t bits = data[i];
        bits ^= bits >> 4;
        bits ^= bits >> 2;
        bits ^= bits >> 1;
        even += !(bits & 1);
        high += data[i] >> 7;
    }
    // Of plain text about half of the characters is even, and none has the highest bit. A few may be damaged.
    if (length < 100 || high < length / 10 || even < length - length / 20)
        return false;
    for (size_t i = 0; i < length; i++)
        data[i] &= 0x7F;
    return true;
}
