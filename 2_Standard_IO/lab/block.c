#include "block.h"

#include <errno.h>
#include <stdbool.h>
#include <stddef.h>

enum { MAX_RECORD = 48, MIN_READING = -55000, MAX_READING = 150000 };

static bool decode(const char *line, size_t size, long *out)
{
    if (size > 0 && line[size - 1] == '\r') {
        --size;
    }
    if (size == 0) {
        return false;
    }
    const bool negative = line[0] == '-';
    size_t cursor = negative ? 1u : 0u;
    if (cursor == size) {
        return false;
    }

    long value = 0;
    const long limit = negative ? -((long)MIN_READING) : MAX_READING;
    for (; cursor < size; ++cursor) {
        if (line[cursor] < '0' || line[cursor] > '9') {
            return false;
        }
        const long digit = line[cursor] - '0';
        if (value > (limit - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    *out = negative ? -value : value;
    return true;
}

int cb_filter_readings(FILE *input, FILE *output, FILE *errors)
{
    if (input == NULL || output == NULL || errors == NULL ||
        input == output || input == errors || output == errors) {
        errno = EINVAL;
        return -1;
    }

    char line[MAX_RECORD];
    size_t size = 0;
    bool oversized = false;
    int result = 0;

    for (;;) {
        const int byte = fgetc(input);
        if (byte == EOF && ferror(input)) {
            return -1;
        }
        if (byte == EOF || byte == '\n') {
            if (byte == EOF && size == 0 && !oversized) {
                break;
            }
            long reading = 0;
            if (!oversized && decode(line, size, &reading)) {
                if (fprintf(output, "%ld\n", reading) < 0) {
                    return -1;
                }
            } else {
                if (fputs(oversized ? "record too long\n" : "invalid reading\n", errors) == EOF) {
                    return -1;
                }
                result = 1;
            }
            if (byte == EOF) {
                break;
            }
            size = 0;
            oversized = false;
        } else if (size < sizeof(line)) {
            line[size++] = (char)(unsigned char)byte;
        } else {
            oversized = true;
        }
    }

    if (fflush(output) == EOF || fflush(errors) == EOF) {
        return -1;
    }
    return result;
}
