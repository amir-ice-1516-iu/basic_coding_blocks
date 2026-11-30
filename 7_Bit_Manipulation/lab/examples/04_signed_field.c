/* Sign-extend a packed 12-bit sample. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static bool decode_signed12(uint16_t bits, int32_t *out)
{
    if (!out || bits > UINT16_C(0x0fff)) return false;
    int32_t value = (int32_t)bits;
    if (bits & UINT16_C(0x0800)) value -= INT32_C(4096);
    *out = value;
    return true;
}

int main(void)
{
    int32_t sample;
    if (!decode_signed12(0x07ff, &sample) || sample != 2047 ||
        !decode_signed12(0x0800, &sample) || sample != -2048 ||
        decode_signed12(0x1000, &sample) || sample != -2048 ||
        !decode_signed12(0x0fff, &sample) || sample != -1) return 1;
    puts("12-bit signed field handles both edges without a signed shift");
    return 0;
}
