#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static bool channel_update(uint32_t *bits, unsigned channel, bool on)
{
    if (!bits || channel >= 32u) return false;
    uint32_t mask = UINT32_C(1) << channel;
    *bits = on ? *bits | mask : *bits & ~mask;
    return true;
}

int main(void)
{
    uint32_t dirty = 0;
    if (!channel_update(&dirty, 0, true) || !channel_update(&dirty, 31, true) ||
        dirty != UINT32_C(0x80000001) || channel_update(&dirty, 32, true) ||
        !channel_update(&dirty, 0, false) || dirty != UINT32_C(0x80000000))
        return 1;
    puts("bitset: track dirty channels 0..31 in four bytes");
    return 0;
}
