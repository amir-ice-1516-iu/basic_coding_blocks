#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static bool write_escaped(FILE *out, const unsigned char *bytes, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        const unsigned char ch = bytes[i];
        if (ch >= 32 && ch <= 126 && ch != '\\') {
            if (fputc((int)ch, out) == EOF) return false;
        } else if (fprintf(out, "\\x%02X", (unsigned)ch) < 0) return false;
    }
    return fflush(out) == 0;
}

int main(void)
{
    FILE *out = tmpfile();
    if (!out) return 1;
    const unsigned char raw[] = {'A', '\n', 0x1b, '\\'};
    const char expected[] = "A\\x0A\\x1B\\x5C";
    char actual[sizeof(expected)] = {0};
    const bool pass = write_escaped(out, raw, sizeof(raw)) &&
        fseek(out, 0, SEEK_SET) == 0 &&
        fread(actual, 1, sizeof(actual), out) == sizeof(expected) - 1 &&
        strcmp(actual, expected) == 0;
    if (fclose(out) != 0 || !pass) return 1;
    puts(actual);
    return 0;
}
