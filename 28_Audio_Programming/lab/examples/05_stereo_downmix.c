#include <stdint.h>
#include <stdio.h>

static int16_t mix_pair(int16_t left, int16_t right)
{
    /* Promote before addition; divide before narrowing. */
    return (int16_t)(((int32_t)left + (int32_t)right) / 2);
}

int main(void)
{
    if (mix_pair(INT16_MAX, INT16_MAX) != INT16_MAX ||
        mix_pair(INT16_MIN, INT16_MIN) != INT16_MIN ||
        mix_pair(1234, -1234) != 0 || mix_pair(2, 4) != 3) {
        return 1;
    }
    puts("Stereo downmix handled full-range signed samples without wrap.");
    return 0;
}
