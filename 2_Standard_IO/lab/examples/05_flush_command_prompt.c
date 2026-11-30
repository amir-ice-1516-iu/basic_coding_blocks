#define _POSIX_C_SOURCE 200809L
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* Flush a prompt before waiting for an operator, not after reading input. */
static bool prompt_confirm(FILE *input, FILE *output)
{
    char line[8];
    if (fputs("Continue? [y/N] ", output) == EOF || fflush(output) == EOF)
        return false;
    if (!fgets(line, sizeof(line), input))
        return false;
    if (strchr(line, '\n') == NULL) {
        int ch;
        do { ch = fgetc(input); } while (ch != '\n' && ch != EOF);
        return false;
    }
    return strcmp(line, "y\n") == 0;
}

int main(void)
{
    FILE *input = tmpfile(), *output = tmpfile();
    if (!input || !output) return 1;
    if (fputs("y\nlong wrong line\n", input) == EOF || fseek(input, 0, SEEK_SET) != 0 ||
        !prompt_confirm(input, output) || prompt_confirm(input, output) ||
        prompt_confirm(input, output)) return 1;
    char text[16];
    if (pread(fileno(output), text, sizeof(text), 0) != (ssize_t)sizeof(text) ||
        memcmp(text, "Continue? [y/N] ", sizeof(text)) != 0) return 1;
    if (fclose(input) != 0 || fclose(output) != 0) return 1;
    puts("prompt: flushed before reading and defaulted to no");
    return 0;
}
