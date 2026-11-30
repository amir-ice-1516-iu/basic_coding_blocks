#include "block.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    int32_t storage[3];
    const int32_t samples[] = {1000, 1100, 1200, 900, 1300};
    struct cb_window w;
    if (!cb_window_init(&w, storage, 3)) return 1;
    for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i) {
        struct cb_summary result;
        if (!cb_window_push(&w, samples[i], &result)) return 1;
        printf("n=%zu sum=%" PRId64 "\n", result.count, result.sum);
    }
    return 0;
}
