/* Count faults without rollover hiding the problem. */
#include <stdint.h>
#include <stdio.h>

static uint32_t count_faults(uint32_t total, uint32_t delta)
{
    return delta > UINT32_MAX - total ? UINT32_MAX : total + delta;
}

int main(void)
{
    if (count_faults(0, 0) != 0 || count_faults(10, 5) != 15 ||
        count_faults(UINT32_MAX - 1u, 1) != UINT32_MAX ||
        count_faults(UINT32_MAX - 1u, 2) != UINT32_MAX ||
        count_faults(UINT32_MAX, 0) != UINT32_MAX) return 1;
    puts("fault total saturates at the maximum instead of silently wrapping");
    return 0;
}
