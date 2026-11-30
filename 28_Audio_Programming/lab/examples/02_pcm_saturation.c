#include <math.h>
#include <stdint.h>
#include <stdio.h>

static int to_pcm16(double sample, int16_t *out)
{
    if (!isfinite(sample)) {
        return 0;
    }
    if (sample >= 1.0) {
        *out = INT16_MAX;
    } else if (sample <= -1.0) {
        *out = INT16_MIN;
    } else {
        *out = (int16_t)lround(sample * (sample < 0 ? 32768.0 : 32767.0));
    }
    return 1;
}

int main(void)
{
    int16_t hi, lo, zero;
    if (!to_pcm16(1.5, &hi) || !to_pcm16(-1.5, &lo) || !to_pcm16(0.0, &zero) ||
        hi != INT16_MAX || lo != INT16_MIN || zero != 0 || to_pcm16(NAN, &zero)) {
        return 1;
    }
    puts("Out-of-range samples were saturated, not wrapped.");
    return 0;
}
