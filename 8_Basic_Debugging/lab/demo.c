#include "block.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    struct cb_trace t;
    struct cb_trace_item buffer[2];
    if (!cb_trace_init(&t, buffer, 2) || !cb_trace_push(&t, 100, CB_START) ||
        !cb_trace_push(&t, 107, CB_LINK_DOWN) || !cb_trace_push(&t, 109, CB_TIMEOUT)) return 1;
    for (size_t i = 0; i < t.used; ++i) {
        struct cb_trace_item entry;
        if (!cb_trace_at(&t, i, &entry)) return 1;
        printf("#%" PRIu64 " tick=%" PRIu64 " event=%d\n",
               entry.sequence, entry.tick, (int)entry.event);
    }
    printf("overwritten=%" PRIu64 "\n", t.discarded);
    return 0;
}
