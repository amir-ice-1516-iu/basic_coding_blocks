#include "block.h"
#include <inttypes.h>
#include <stdio.h>

static int console(void *context, uint16_t sensor, int32_t reading)
{
    FILE *out = context;
    return fprintf(out, "sensor %u: %" PRId32 "\n", (unsigned)sensor, reading) < 0 ? -1 : 0;
}

int main(void)
{
    struct reporter reporter;
    if (!reporter_init(&reporter, 0, 120, console, stdout)) return 1;
    struct reporter_result r = reporter_report(&reporter, 7, 42);
    return r.status == REPORTER_OK ? 0 : 1;
}
