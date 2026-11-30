/* Check a version before interpreting extension bytes. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

enum decoded { DECODED, TRUNCATED, UNSUPPORTED_VERSION, INVALID };
struct sample { uint8_t channel, value; };

static enum decoded decode(const uint8_t *data, size_t length, struct sample *out)
{
    if (!data || !out) return INVALID;
    if (length < 2) return TRUNCATED;
    if (data[0] != 1) return UNSUPPORTED_VERSION;
    if (data[1] != 2) return INVALID; /* V1 payload length. */
    if (length < 4) return TRUNCATED;
    if (length != 4 || data[2] == 0) return INVALID;
    *out = (struct sample){data[2], data[3]};
    return DECODED;
}

int main(void)
{
    const uint8_t good[] = {1, 2, 7, 81}, v2[] = {2, 3, 4, 5, 6};
    struct sample out = {9, 9};
    if (decode(v2, sizeof(v2), &out) != UNSUPPORTED_VERSION || out.channel != 9 ||
        decode(good, 3, &out) != TRUNCATED || out.value != 9 ||
        decode(good, sizeof(good), &out) != DECODED || out.channel != 7 || out.value != 81)
        return 1;
    puts("an unsupported version does not update the destination struct");
    return 0;
}
