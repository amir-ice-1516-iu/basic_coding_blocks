#include <stdint.h>
#include <stdio.h>

static int scale(int32_t value, int32_t low, int32_t high, uint16_t pixels, uint16_t *out)
{
    if (low >= high || pixels == 0) {
        return 0;
    }
    if (value < low) value = low;
    if (value > high) value = high;
    int64_t offset = (int64_t)value - low;
    int64_t range = (int64_t)high - low;
    *out = (uint16_t)(offset * (pixels - 1u) / range);
    return 1;
}

int main(void)
{
    uint16_t position;
    if (!scale(-1, 0, 100, 11, &position) || position != 0 ||
        !scale(101, 0, 100, 11, &position) || position != 10 ||
        scale(50, 100, 100, 11, &position) ||
        !scale(50, 0, 100, 11, &position) || position != 5) {
        return 1;
    }
    printf("Sample at half scale maps to pixel %u.\n", (unsigned int)position);
    return 0;
}
