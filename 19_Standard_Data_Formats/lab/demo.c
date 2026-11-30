#include "block.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    const char line[] = "v1\tmeter-17\t42\t12500\n";
    struct reading value;
    if (reading_parse(line, sizeof line - 1, &value) != 0)
        return 1;
    printf("%s #%" PRIu32 ": %" PRId32 " mV\n", value.device,
           value.sequence, value.millivolts);
    return 0;
}
