#include <stdio.h>

/* Always quote one CSV field; double interior quote characters. */
static int csv_field(FILE *out, const char *value)
{
    if (fputc('"', out) == EOF)
        return -1;
    for (; *value != '\0'; ++value) {
        if (*value == '"' && fputc('"', out) == EOF)
            return -1;
        if (fputc((unsigned char)*value, out) == EOF)
            return -1;
    }
    return fputc('"', out) == EOF ? -1 : 0;
}

int main(void)
{
    if (csv_field(stdout, "pump, \"A\"") != 0 || fputs(",12500\n", stdout) == EOF)
        return 1;
    return fflush(stdout) != 0;
}
