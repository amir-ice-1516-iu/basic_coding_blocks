#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "block.h"

static void matches(FILE *stream, const char *expected)
{
    char actual[128];
    assert(fseek(stream, 0L, SEEK_SET) == 0);
    const size_t got = fread(actual, 1, sizeof(actual), stream);
    assert(!ferror(stream));
    assert(got == strlen(expected));
    assert(memcmp(actual, expected, got) == 0);
}

int main(void)
{
    FILE *input = tmpfile(), *output = tmpfile(), *errors = tmpfile();
    assert(input && output && errors);
    assert(fputs("-55000\r\n150000\n150001\n", input) >= 0);
    for (int i = 0; i < 60; ++i) assert(fputc('0', input) == '0');
    assert(fputs("\n12", input) >= 0);
    assert(fputc('\0', input) == 0);
    assert(fputs("3\n-00007", input) >= 0);
    assert(fseek(input, 0L, SEEK_SET) == 0);
    assert(cb_filter_readings(input, output, errors) == 1);
    matches(output, "-55000\n150000\n-7\n");
    matches(errors, "invalid reading\nrecord too long\ninvalid reading\n");
    assert(cb_filter_readings(NULL, output, errors) == -1);
    assert(fclose(input) == 0);
    assert(fclose(output) == 0);
    assert(fclose(errors) == 0);

    input = tmpfile(); output = tmpfile(); errors = tmpfile();
    assert(input && output && errors);
    assert(cb_filter_readings(input, output, errors) == 0);
    matches(output, "");
    matches(errors, "");
    assert(fclose(input) == 0);
    assert(fclose(output) == 0);
    assert(fclose(errors) == 0);
    puts("reading stream contracts passed");
    return 0;
}
