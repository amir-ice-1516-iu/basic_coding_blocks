#include "block.h"

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    cb_interval windows[] = {{25, 35}, {10, 20}, {15, 28}, {40, 42}};
    size_t count = sizeof(windows) / sizeof(windows[0]);
    uint64_t total;
    if (!cb_intervals_merge(windows, &count, &total)) return 1;
    for (size_t i = 0; i < count; ++i)
        printf("[%" PRIu64 ", %" PRIu64 ")\n", windows[i].start, windows[i].end);
    printf("Downtime: %" PRIu64 " ticks\n", total);
    return 0;
}
