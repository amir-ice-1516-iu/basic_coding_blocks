#include "block.h"
#include <errno.h>
#include <string.h>

static int source_char(unsigned char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_' || c == '-';
}

static int timestamp_shape(const char *value)
{
    const char mask[] = "0000-00-00T00:00:00Z";
    if (strlen(value) != sizeof mask - 1)
        return 0;
    for (size_t i = 0; i < sizeof mask - 1; ++i) {
        if (mask[i] == '0' ? value[i] < '0' || value[i] > '9'
                           : value[i] != mask[i])
            return 0;
    }
    return 1;
}

static uint64_t *counter_for(char line[], struct log_stats *state)
{
    char *fields[5] = {line};
    size_t n = 1;
    for (char *p = line; *p != '\0'; ++p) {
        if (*p != '\t')
            continue;
        if (n == 5)
            return &state->malformed;
        *p = '\0';
        fields[n++] = p + 1;
    }
    if (n != 5 || !timestamp_shape(fields[0]))
        return &state->malformed;
    const char *source = fields[3];
    const size_t length = strlen(source);
    if (length == 0 || length > 32)
        return &state->malformed;
    for (size_t i = 0; i < length; ++i)
        if (!source_char((unsigned char)source[i]))
            return &state->malformed;

    const char *attempt = fields[4];
    const size_t digits = strlen(attempt);
    if (digits == 0 || digits > 4 || *attempt == '0')
        return &state->malformed;
    unsigned value = 0;
    for (size_t i = 0; i < digits; ++i) {
        if (attempt[i] < '0' || attempt[i] > '9')
            return &state->malformed;
        value = 10u * value + (unsigned)(attempt[i] - '0');
    }
    if (value > 1000)
        return &state->malformed;
    if (strcmp(fields[1], "INFO") == 0 && strcmp(fields[2], "sample_ok") == 0)
        return &state->ok;
    if (strcmp(fields[1], "WARN") == 0 && strcmp(fields[2], "sample_timeout") == 0)
        return &state->timeout;
    if (strcmp(fields[1], "ERROR") == 0 && strcmp(fields[2], "sample_failed") == 0)
        return &state->failed;
    return &state->malformed;
}

int log_summarize(FILE *stream, struct log_stats *out)
{
    if (stream == NULL || out == NULL)
        return EINVAL;
    struct log_stats local = {0, 0, 0, 0};
    char line[96];
    size_t used = 0;
    int invalid = 0;
    for (;;) {
        const int byte = fgetc(stream);
        if (byte == EOF && ferror(stream))
            return EIO;
        if (byte == '\n' || byte == EOF) {
            if (byte == EOF && used == 0 && !invalid)
                break;
            line[used] = '\0';
            uint64_t *counter = invalid ? &local.malformed : counter_for(line, &local);
            if (*counter == UINT64_MAX)
                return EOVERFLOW;
            ++*counter;
            if (byte == EOF)
                break;
            used = 0;
            invalid = 0;
        } else if (byte == 0 || used == sizeof line - 1) {
            invalid = 1; /* Drain this malformed record through newline. */
        } else if (!invalid) {
            line[used++] = (char)byte;
        }
    }
    *out = local;
    return 0;
}
