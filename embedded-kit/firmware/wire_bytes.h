#ifndef EB_WIRE_BYTES_H
#define EB_WIRE_BYTES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Read an unaligned little-endian field without casting the byte buffer. */
static inline bool eb_read_le32(const uint8_t *buf, size_t len, uint32_t *out)
{
    if (buf == NULL || out == NULL || len < 4) return false;
    *out = (uint32_t)buf[0] | ((uint32_t)buf[1] << 8) |
           ((uint32_t)buf[2] << 16) | ((uint32_t)buf[3] << 24);
    return true;
}

/* Check len before writing any byte. */
static inline bool eb_write_le32(uint8_t *buf, size_t len, uint32_t value)
{
    if (buf == NULL || len < 4) return false;
    for (unsigned int i = 0; i < 4; ++i) buf[i] = (uint8_t)(value >> (8u * i));
    return true;
}

/* CRC-16/CCITT-FALSE (poly 0x1021, init 0xFFFF, check 0x29B1).
 * buf must point to len valid bytes, or may be NULL when len is zero.
 * This detects accidental corruption, not tampering or authenticity. */
static inline uint16_t eb_crc16_ccitt_false(const uint8_t *buf, size_t len)
{
    uint16_t crc = UINT16_C(0xffff);
    for (size_t i = 0; i < len; ++i) {
        crc ^= (uint16_t)((uint32_t)buf[i] << 8);
        for (unsigned int bit = 0; bit < 8; ++bit) {
            uint32_t shifted = (uint32_t)crc << 1;
            if ((crc & UINT16_C(0x8000)) != 0) shifted ^= UINT32_C(0x1021);
            crc = (uint16_t)shifted;
        }
    }
    return crc;
}
#endif
