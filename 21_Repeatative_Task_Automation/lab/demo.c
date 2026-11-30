#include "block.h"
#include <inttypes.h>
#include <stdio.h>

static int clock_value(void *context, uint64_t *out)
{
    *out = *(uint64_t *)context;
    return 0;
}
static int wait_until(void *context, uint64_t ns)
{
    *(uint64_t *)context = ns;
    return 0;
}
static int sample(void *context)
{
    uint64_t *now = context;
    printf("sample at %" PRIu64 " ms\n", *now / UINT64_C(1000000));
    *now += UINT64_C(1400000000);
    return 0;
}
int main(void)
{
    uint64_t now = 0;
    return periodic_run(UINT64_C(1000000000), 3, clock_value, wait_until, sample, &now) != 0;
}
