#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <errno.h>
#include <string.h>

struct event_info { const char *level; const char *code; };
static const struct event_info events[] = {
    {"INFO", "sample_ok"},
    {"WARN", "sample_timeout"},
    {"ERROR", "sample_failed"}
};

static int source_char(unsigned char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_' || c == '-';
}

int log_write(FILE *stream, enum log_event event, const char *source,
              unsigned attempt, time_t when)
{
    if (stream == NULL || source == NULL || (unsigned)event >= sizeof events / sizeof events[0] ||
        attempt == 0 || attempt > 1000)
        return EINVAL;
    const size_t length = strnlen(source, 33);
    if (length == 0 || length > 32)
        return EINVAL;
    for (size_t i = 0; i < length; ++i)
        if (!source_char((unsigned char)source[i]))
            return EINVAL;

    struct tm split;
    if (gmtime_r(&when, &split) == NULL || split.tm_year < 70 || split.tm_year > 8099)
        return EOVERFLOW;
    char stamp[21];
    if (strftime(stamp, sizeof stamp, "%Y-%m-%dT%H:%M:%SZ", &split) != 20)
        return EOVERFLOW;
    char line[96];
    const int count = snprintf(line, sizeof line, "%s\t%s\t%s\t%s\t%u\n",
                               stamp, events[event].level, events[event].code, source, attempt);
    if (count < 0 || (size_t)count >= sizeof line)
        return EOVERFLOW;
    const size_t len = (size_t)count;
    return fwrite(line, 1, len, stream) == len && !ferror(stream) ? 0 : EIO;
}
