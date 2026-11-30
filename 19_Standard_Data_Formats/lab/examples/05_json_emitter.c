#include "block.h"
#include <inttypes.h>
#include <stdio.h>

/* DEVICE is already restricted to ASCII letters, digits, underscore and dash. */
int main(void)
{
    const char input[] = "v1\tpump-1\t7\t12500";
    struct reading r;
    if (reading_parse(input, sizeof input - 1, &r) != 0)
        return 1;
    if (printf("{\"v\":1,\"device\":\"%s\",\"seq\":%" PRIu32
               ",\"mV\":%" PRId32 "}\n", r.device, r.sequence, r.millivolts) < 0)
        return 1;
    return fflush(stdout) != 0;
}
