/* Capture which status bits actually changed. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct delta { uint32_t rose, fell; };
static bool status_delta(uint32_t before, uint32_t after, uint32_t relevant,
                         struct delta *out)
{
    if (!out) return false;
    const uint32_t changed = (before ^ after) & relevant;
    *out = (struct delta){changed & after, changed & before};
    return changed != 0;
}

int main(void)
{
    struct delta observed;
    if (status_delta(0, 8, 0x07, &observed) || observed.rose || observed.fell) return 1;
    if (!status_delta(0x05, 0x06, 0x07, &observed) ||
        observed.rose != 2 || observed.fell != 1) return 1;
    if (status_delta(0, 1, 0x07, NULL)) return 1;
    puts("bit 1 rose; bit 0 fell; unchanged bits omitted");
    return 0;
}
