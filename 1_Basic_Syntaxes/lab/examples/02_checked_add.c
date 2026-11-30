#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Check before adding. Failure leaves the destination untouched. */
static bool checked_add_u32(uint32_t a, uint32_t b, uint32_t *out)
{
    if (!out || b > UINT32_MAX - a) return false;
    *out = a + b;
    return true;
}

int main(void)
{
    uint32_t next = 7;
    if (checked_add_u32(UINT32_MAX, 1, &next) || next != 7 ||
        !checked_add_u32(UINT32_MAX - UINT32_C(1), 1, &next) ||
        next != UINT32_MAX || checked_add_u32(1, 2, NULL)) return 1;
    puts("checked addition: rejected overflow, accepted exact limit");
    return 0;
}
