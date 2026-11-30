#include "block.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    const int32_t samples[] = {72000, 81000, 77000, 74000};
    int alarm = 0;
    for (size_t i = 0; i < sizeof samples / sizeof samples[0]; ++i) {
        if (alarm_step(alarm, 1, samples[i], 75000, 80000, &alarm) != PRESENTER_OK) {
            return 1;
        }
        printf("%" PRId32 " C -> %s\n", samples[i] / 1000, alarm ? "alarm" : "normal");
    }
    return 0;
}
