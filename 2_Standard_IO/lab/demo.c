#include "block.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--stdin") == 0) {
        const int result = cb_filter_readings(stdin, stdout, stderr);
        if (result < 0) {
            perror("reading filter");
            return 2;
        }
        return result;
    }
    if (argc != 1) {
        fputs("Usage: demo [--stdin]\n", stderr);
        return 2;
    }
    FILE *sample = tmpfile();
    if (sample == NULL) {
        perror("tmpfile");
        return 2;
    }
    if (fputs("21500\ninvalid\n-400\r\n", sample) == EOF ||
        fseek(sample, 0L, SEEK_SET) != 0) {
        perror("sample");
        (void)fclose(sample);
        return 2;
    }
    const int result = cb_filter_readings(sample, stdout, stderr);
    const int closed = fclose(sample);
    return result == 1 && closed == 0 ? 0 : 2;
}
