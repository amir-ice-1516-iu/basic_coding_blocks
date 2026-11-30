#include <math.h>
#include <stdint.h>
#include <stdio.h>

static int rms(const int16_t *data, size_t size, double *out)
{
    if (size == 0u) {
        return 0;
    }
    double square_sum = 0;
    for (size_t i = 0; i < size; ++i) {
        double x = data[i] / 32768.0;
        square_sum += x * x;
    }
    *out = sqrt(square_sum / (double)size);
    return 1;
}

int main(void)
{
    const int16_t block[] = {16384, -16384, 16384, -16384};
    double level;
    if (!rms(block, 4, &level) || level != 0.5 || rms(block, 0, &level)) {
        return 1;
    }
    printf("Normalized RMS level: %.2f\n", level);
    return 0;
}
