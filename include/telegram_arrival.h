#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * When each part of the received P1 data came in. The UART buffers the telegrams while the reader waits, so the moment
 * a telegram started is only known by noting the buffer's length over time.
 */
#define TELEGRAM_ARRIVAL_SAMPLES 64

typedef struct TelegramArrival {
    size_t length[TELEGRAM_ARRIVAL_SAMPLES]; // bytes received so far
    int64_t at_us[TELEGRAM_ARRIVAL_SAMPLES]; // when that length was first seen
    int count;
} TelegramArrival;

/** Note the number of bytes received so far; only a change is kept. */
static inline void telegram_arrival_note(TelegramArrival *arrival, size_t length, int64_t now_us)
{
    if (length == 0 || arrival->count >= TELEGRAM_ARRIVAL_SAMPLES)
        return;
    if (arrival->count > 0 && arrival->length[arrival->count - 1] == length)
        return;
    arrival->length[arrival->count] = length;
    arrival->at_us[arrival->count] = now_us;
    arrival->count++;
}

/** When the byte at this offset came in; 0 when unknown. */
static inline int64_t telegram_arrival_at(const TelegramArrival *arrival, size_t offset)
{
    for (int i = 0; i < arrival->count; i++)
        if (arrival->length[i] > offset)
            return arrival->at_us[i];
    return 0;
}

#ifdef __cplusplus
}
#endif
