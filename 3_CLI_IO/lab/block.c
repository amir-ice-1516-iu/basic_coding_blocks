#include "block.h"

#include <stdbool.h>
#include <stddef.h>
#include <string.h>

static bool number(const char *s, long *out)
{
    if (s == NULL || s[0] == '\0') return false;
    const bool negative = *s == '-';
    s += negative ? 1 : 0;
    long value = 0;
    unsigned count = 0;
    for (; *s != '\0'; ++s) {
        if (++count > 6 || *s < '0' || *s > '9') return false;
        value = value * 10 + (*s - '0');
    }
    if (count == 0) return false;
    *out = negative ? -value : value;
    return true;
}

static enum cb_cli_status emit(FILE *stream, const char *line,
                               enum cb_cli_status status)
{
    return fputs(line, stream) == EOF || fflush(stream) == EOF ? CB_CLI_IO : status;
}

enum cb_cli_status cb_alarm_cli(int argc, const char *const argv[],
                                FILE *output, FILE *errors)
{
    static const char usage[] = "usage: demo READING [--min N] [--max N]\n";
    if (!output || !errors || argc < 0 || (argc > 0 && !argv)) return CB_CLI_IO;
    if (argc == 1 && argv[0] && strcmp(argv[0], "--help") == 0)
        return emit(output, usage, CB_CLI_OK);

    long reading, min = 10, max = 30;
    bool seen_min = false, seen_max = false;
    if (argc == 0 || !number(argv[0], &reading))
        return emit(errors, usage, CB_CLI_USAGE);
    for (int i = 1; i < argc;) {
        if (i + 1 >= argc || !argv[i])
            return emit(errors, usage, CB_CLI_USAGE);
        if (!seen_min && strcmp(argv[i], "--min") == 0 && number(argv[i + 1], &min))
            seen_min = true;
        else if (!seen_max && strcmp(argv[i], "--max") == 0 && number(argv[i + 1], &max))
            seen_max = true;
        else
            return emit(errors, usage, CB_CLI_USAGE);
        i += 2;
    }
    if (min > max)
        return emit(errors, "error: minimum exceeds maximum\n", CB_CLI_USAGE);
    if (reading < min) return emit(output, "LOW\n", CB_CLI_ALARM);
    if (reading > max) return emit(output, "HIGH\n", CB_CLI_ALARM);
    return emit(output, "OK\n", CB_CLI_OK);
}
