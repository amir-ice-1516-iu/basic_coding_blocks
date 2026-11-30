#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Sample and now use the same monotonic millisecond counter. The observed
 * interval must be less than one complete 32-bit counter wrap. */
static bool fresh(uint32_t now, uint32_t sample, uint32_t window_ms)
{
    return now - sample <= window_ms;
}

int main(void)
{
    if (!fresh(104, 100, 5) || fresh(106, 100, 5) ||
        !fresh(1, UINT32_MAX - 1u, 3)) {
        return 1;
    }
    puts("Freshness changed to stale after the age limit.");
    return 0;
}
