#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

/* Marshal a 32-bit field explicitly; never transmit a native C struct. */
int main(void)
{
    const uint32_t value = UINT32_C(0x12345678);
    unsigned char wire[4];
    uint32_t roundtrip = 0;
    for (unsigned i = 0; i < 4; ++i)
        wire[i] = (unsigned char)(value >> (24u - 8u*i));
    for (unsigned i = 0; i < 4; ++i)
        roundtrip = (roundtrip << 8) | wire[i];
    printf("network order: %02x %02x %02x %02x\n", (unsigned)wire[0],
           (unsigned)wire[1], (unsigned)wire[2], (unsigned)wire[3]);
    return roundtrip != value;
}
