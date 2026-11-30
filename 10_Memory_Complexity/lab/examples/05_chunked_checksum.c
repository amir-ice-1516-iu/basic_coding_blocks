/* Process one source chunk at a time. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct checksum { uint32_t modsum; };
static void add_chunk(struct checksum *s, const uint8_t *bytes, size_t len)
{
    for (size_t i = 0; i < len; ++i) s->modsum += bytes[i];
}

int main(void)
{
    const uint8_t fixture[] = {1, 7, 0xff, 5, 0};
    uint8_t scratch[2];
    struct checksum streaming = {0}, direct = {0};
    for (size_t pos = 0; pos < sizeof(fixture); ) {
        size_t n = sizeof(fixture) - pos;
        if (n > sizeof(scratch)) n = sizeof(scratch);
        memcpy(scratch, fixture + pos, n); /* stands in for a device read */
        add_chunk(&streaming, scratch, n);
        pos += n;
    }
    add_chunk(&direct, fixture, sizeof(fixture));
    add_chunk(&streaming, NULL, 0);
    if (streaming.modsum != direct.modsum || streaming.modsum != 268) return 1;
    puts("chunk boundaries do not change this sum; scratch storage is constant");
    return 0;
}
