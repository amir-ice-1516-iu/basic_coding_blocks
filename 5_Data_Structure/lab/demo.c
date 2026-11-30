#include "block.h"

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t ids[2];
    cb_recent_events recent;
    if (!cb_recent_init(&recent, ids, 2)) return 1;
    const uint32_t sample[] = {1, 2, 1, 3, 2};
    for (size_t i = 0; i < sizeof(sample) / sizeof(sample[0]); ++i) {
        enum cb_event_result r = cb_recent_observe(&recent, sample[i]);
        printf("event %" PRIu32 ": %s\n", sample[i],
               r == CB_EVENT_NEW ? "new" : "repeat");
    }
    return 0;
}
