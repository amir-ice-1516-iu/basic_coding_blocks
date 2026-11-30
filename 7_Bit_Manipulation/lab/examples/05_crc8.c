/* Detect wire corruption with a known CRC-8 vector. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* CRC-8/SMBUS: poly 0x07, init 0, no reflection, xorout 0. */
static uint8_t crc8(const uint8_t *data, size_t len)
{
    uint8_t crc = 0;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (unsigned j = 0; j < 8; ++j) {
            const unsigned shift = (unsigned)crc << 1;
            crc = (uint8_t)(shift ^ ((crc & UINT8_C(0x80)) ? 0x07u : 0u));
        }
    }
    return crc;
}

int main(void)
{
    uint8_t frame[] = {0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39};
    if (crc8(frame, sizeof(frame)) != 0xf4 || crc8(NULL, 0) != 0) return 1;
    frame[0] ^= 1;
    if (crc8(frame, sizeof(frame)) == 0xf4) return 1;
    puts("CRC-8 check vector matched; one flipped bit was detected");
    return 0;
}
