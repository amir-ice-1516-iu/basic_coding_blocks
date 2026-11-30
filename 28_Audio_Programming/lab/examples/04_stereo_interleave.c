#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* Inputs and output must not overlap. */
static int interleave(const int16_t *left, const int16_t *right, size_t frames,
                      int16_t *out, size_t samples)
{
    if (frames > samples / 2u) {
        return 0;
    }
    for (size_t i = 0; i < frames; ++i) {
        out[i * 2u] = left[i];
        out[i * 2u + 1u] = right[i];
    }
    return 1;
}

int main(void)
{
    const int16_t left[] = {1, 2}, right[] = {-1, -2}, expected[] = {1, -1, 2, -2};
    int16_t stereo[4];
    if (!interleave(left, right, 2, stereo, 4) || memcmp(expected, stereo, sizeof stereo) ||
        interleave(left, right, 2, stereo, 3)) {
        return 1;
    }
    puts("Interleaved two stereo frames in left, right order.");
    return 0;
}
