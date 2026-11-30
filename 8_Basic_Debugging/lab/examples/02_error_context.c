/* Retain a typed failure and its operation stage. */
#include <stdio.h>

enum stage { STAGE_OPEN, STAGE_CONFIGURE, STAGE_READ };
enum fault { FAULT_NONE, FAULT_SETUP, FAULT_IO };
struct result { enum fault code; enum stage where; };

/* No hardware is touched. A failed prerequisite stops later work. */
static struct result simulate(int bool_config, int bool_read)
{
    if (!bool_config) return (struct result){FAULT_SETUP, STAGE_CONFIGURE};
    if (!bool_read) return (struct result){FAULT_IO, STAGE_READ};
    return (struct result){FAULT_NONE, STAGE_READ};
}

int main(void)
{
    const struct result a = simulate(0, 0), b = simulate(1, 0);
    if (a.code != FAULT_SETUP || a.where != STAGE_CONFIGURE ||
        b.code != FAULT_IO || b.where != STAGE_READ ||
        simulate(1, 1).code != FAULT_NONE) return 1;
    printf("fault=%d stage=%d; raw payload omitted\n", (int)b.code, (int)b.where);
    return 0;
}
