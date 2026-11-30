#include "block.h"
#include <stdio.h>

static int show(void *context, const unsigned char *bytes, size_t size)
{
    FILE *out = context;
    return fwrite(bytes, 1, size, out) != size || fputc('\n', out) == EOF;
}

int main(void)
{
    const unsigned char wire[] = {
        0, 0, 0, 5, 'r', 'e', 'a', 'd', 'y', 0, 0, 0, 2, 'o', 'k'
    };
    unsigned char storage[8];
    frame_decoder d;
    if (!frame_init(&d, storage, sizeof storage) ||
        !frame_feed(&d, wire, 2, show, stdout) ||
        !frame_feed(&d, wire + 2, 5, show, stdout) ||
        !frame_feed(&d, wire + 7, sizeof wire - 7, show, stdout) ||
        !frame_finish(&d)) {
        return 1;
    }
    return fflush(stdout) == EOF;
}
