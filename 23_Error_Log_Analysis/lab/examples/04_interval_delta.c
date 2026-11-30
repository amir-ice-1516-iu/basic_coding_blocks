#include "block.h"
#include <inttypes.h>
#include <stdio.h>

/* Counter resets are discontinuities, not exceptionally small deltas. */
static int delta(uint64_t before, uint64_t after, uint64_t *out)
{
    if (after < before)
        return -1;
    *out = after - before;
    return 0;
}

int main(void)
{
    const struct log_stats before = {.timeout = 48}, after = {.timeout = 56};
    uint64_t count;
    if (delta(before.timeout, after.timeout, &count) != 0 || count != 8 ||
        delta(after.timeout, 0, &count) != -1)
        return 1;
    printf("interval timeouts=%" PRIu64 "; reset requires a new baseline\n", count);
    return 0;
}
