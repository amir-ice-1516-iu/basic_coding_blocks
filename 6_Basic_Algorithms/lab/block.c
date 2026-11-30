#include "block.h"

#include <stdlib.h>

static int by_start(const void *lhs, const void *rhs)
{
    const cb_interval *a = lhs, *b = rhs;
    if (a->start > b->start) return 1;
    if (a->start < b->start) return -1;
    return 0;
}

bool cb_intervals_merge(cb_interval *items, size_t *count, uint64_t *total)
{
    if (!count || !total || (*count > 0 && !items) ||
        *count > SIZE_MAX / sizeof(*items))
        return false;
    const size_t n = *count;
    for (size_t i = 0; i < n; ++i)
        if (items[i].start > items[i].end) return false;
    if (n > 1) qsort(items, n, sizeof(*items), by_start);

    size_t written = 0;
    for (size_t i = 0; i < n; ++i) {
        const cb_interval next = items[i];
        if (next.start == next.end) continue;
        if (written > 0 && next.start <= items[written - 1].end) {
            if (next.end > items[written - 1].end) items[written - 1].end = next.end;
        } else {
            items[written++] = next;
        }
    }

    uint64_t ticks = 0;
    for (size_t i = 0; i < written; ++i)
        ticks += items[i].end - items[i].start;

    /* Output windows are disjoint in [0, UINT64_MAX], so their total length
       cannot exceed UINT64_MAX. */
    *total = ticks;
    *count = written;
    return true;
}
