#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "block.h"

static void check(int count, const char *const args[], enum cb_cli_status want,
                  const char *out_text, const char *err_text)
{
    FILE *out = tmpfile(), *err = tmpfile();
    assert(out && err);
    assert(cb_alarm_cli(count, args, out, err) == want);
    char actual[128];
    assert(fseek(out, 0L, SEEK_SET) == 0);
    size_t n = fread(actual, 1, sizeof(actual), out);
    assert(n == strlen(out_text) && memcmp(actual, out_text, n) == 0);
    assert(fseek(err, 0L, SEEK_SET) == 0);
    n = fread(actual, 1, sizeof(actual), err);
    assert(n == strlen(err_text) && memcmp(actual, err_text, n) == 0);
    assert(fclose(out) == 0 && fclose(err) == 0);
}

int main(void)
{
    const char *help = "usage: demo READING [--min N] [--max N]\n";
    check(1, (const char *[]){"30"}, CB_CLI_OK, "OK\n", "");
    check(3, (const char *[]){"-2", "--min", "-2"}, CB_CLI_OK, "OK\n", "");
    check(1, (const char *[]){"31"}, CB_CLI_ALARM, "HIGH\n", "");
    check(1, (const char *[]){"9"}, CB_CLI_ALARM, "LOW\n", "");
    check(1, (const char *[]){"--help"}, CB_CLI_OK, help, "");
    check(0, NULL, CB_CLI_USAGE, "", help);
    check(1, (const char *[]){"9999999"}, CB_CLI_USAGE, "", help);
    check(3, (const char *[]){"20", "--mi", "10"}, CB_CLI_USAGE, "", help);
    check(5, (const char *[]){"20", "--min", "20", "--min", "21"}, CB_CLI_USAGE, "", help);
    check(5, (const char *[]){"20", "--min", "20", "--max", "19"}, CB_CLI_USAGE,
          "", "error: minimum exceeds maximum\n");
    puts("CLI contracts passed");
    return 0;
}
