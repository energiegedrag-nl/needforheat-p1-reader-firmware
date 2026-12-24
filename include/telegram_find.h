#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Find the first whole telegram, from its '/' up to and including its '!', in the bytes that were received. Looks at no
 * byte beyond length. A telegram longer than maxLength is refused: when the '!' of one telegram is lost on a bad line,
 * the next '!' can be several telegrams further on, and that did not fit in the buffer it was copied into.
 *
 * The CRC follows directly after the '!'.
 */
static inline bool telegram_find(const char *data, size_t length, size_t maxLength, size_t *start, size_t *telegramLength)
{
    const char *first = (const char *)memchr(data, '/', length);
    if (first == NULL)
        return false;
    const char *last = (const char *)memchr(first, '!', length - (size_t)(first - data));
    if (last == NULL)
        return false;
    const size_t found = (size_t)(last - first) + 1;
    if (found > maxLength)
        return false;
    *start = (size_t)(first - data);
    *telegramLength = found;
    return true;
}

#ifdef __cplusplus
}
#endif
