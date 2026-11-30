#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Convert signed two's-complement 12-bit ADC counts without implementation-
 * defined unsigned-to-negative signed conversion. Reject off-width inputs. */
static bool decode_adc12(uint16_t packed, int16_t *out)
{
    if (!out || packed > UINT16_C(0x0fff)) return false;
    const int32_t counts = (packed & UINT16_C(0x0800)) ?
        (int32_t)packed - INT32_C(4096) : (int32_t)packed;
    *out = (int16_t)counts;
    return true;
}

int main(void)
{
    int16_t counts = 0;
    if (!decode_adc12(0x07ff, &counts) || counts != 2047 ||
        !decode_adc12(0x0800, &counts) || counts != -2048 ||
        !decode_adc12(0x0fff, &counts) || counts != -1 ||
        decode_adc12(0x1000, &counts) || counts != -1) return 1;
    puts("signed 12-bit sample: boundary cases decode without a platform cast");
    return 0;
}
