#include <stdint.h>
#include <stdio.h>
#include <string.h>

static size_t pack(const unsigned char *payload, size_t n, unsigned char *out, size_t cap)
{
    if (n > UINT32_MAX || cap < 4u || n > cap - 4u) {
        return 0;
    }
    uint32_t v = (uint32_t)n;
    out[0] = (unsigned char)(v >> 24);
    out[1] = (unsigned char)(v >> 16);
    out[2] = (unsigned char)(v >> 8);
    out[3] = (unsigned char)v;
    memcpy(out + 4, payload, n);
    return n + 4u;
}

int main(void)
{
    unsigned char packet[6];
    if (pack((const unsigned char *)"ok", 2, packet, sizeof packet) != sizeof packet ||
        memcmp(packet, "\x00\x00\x00\x02ok", sizeof packet) != 0 ||
        pack((const unsigned char *)"ok", 2, packet, 5) != 0u) {
        return 1;
    }
    puts("Packed 2 payload bytes and 4 header bytes.");
    return 0;
}
