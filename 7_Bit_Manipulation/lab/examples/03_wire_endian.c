/* Pack and unpack a big-endian field. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static bool decode_be16(const uint8_t *bytes, size_t len, uint16_t *out)
{
    if (!bytes || !out || len < 2) return false;
    *out = (uint16_t)(((uint32_t)bytes[0] << 8) | (uint32_t)bytes[1]);
    return true;
}

static bool encode_be16(uint16_t word, uint8_t *bytes, size_t len)
{
    if (!bytes || len < 2) return false;
    bytes[0] = (uint8_t)(word >> 8);
    bytes[1] = (uint8_t)(word & UINT16_C(0xff));
    return true;
}

int main(void)
{
    uint8_t packet[] = {0, 0, 0x7f};
    uint16_t word = 7;
    if (decode_be16(packet, 1, &word) || word != 7 ||
        encode_be16(UINT16_C(0xa123), packet, 1) || packet[0] != 0 ||
        !encode_be16(UINT16_C(0xa123), packet, sizeof(packet)) ||
        !decode_be16(packet, sizeof(packet), &word) || word != UINT16_C(0xa123) ||
        packet[0] != 0xa1 || packet[1] != 0x23 || packet[2] != 0x7f) return 1;
    puts("big-endian wire field decoded without alignment assumptions");
    return 0;
}
