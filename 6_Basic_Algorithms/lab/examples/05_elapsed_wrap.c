#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Caller must observe again in less than one full uint32_t clock period. */
static bool elapsed(uint32_t now, uint32_t start, uint32_t interval)
{
    return (uint32_t)(now - start) >= interval;
}

int main(void)
{
    const uint32_t before_wrap = UINT32_MAX - UINT32_C(3);
    if (elapsed(1, before_wrap, 6) || !elapsed(2, before_wrap, 6) ||
        !elapsed(2, before_wrap, 0) || elapsed(2, 2, 1)) return 1;
    puts("elapsed time: unsigned difference survives one tick counter wrap");
    return 0;
}
