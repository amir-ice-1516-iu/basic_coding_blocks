#include "block.h"
#include <assert.h>

int main(void)
{
    const struct cb_sample rows[] = {{1, 1}, {3, 2}, {3, 3}, {7, 4}, {9, 5}};
    const struct cb_sample unordered[] = {{9, 1}, {2, 2}};
    struct cb_time_index index;
    struct cb_span span = {12, 34};
    assert(!cb_index_init(&index, unordered, 2));
    assert(!cb_index_init(&index, NULL, 1));
    assert(cb_index_init(&index, NULL, 0));
    assert(cb_index_range(&index, 0, UINT64_MAX, &span) && span.begin == span.end);
    assert(cb_index_init(&index, rows, sizeof(rows) / sizeof(rows[0])));
    assert(!cb_index_range(&index, 2, 1, &span));
    for (uint64_t start = 0; start < 12; ++start) {
        for (uint64_t stop = start; stop < 12; ++stop) {
            assert(cb_index_range(&index, start, stop, &span));
            size_t n = 0;
            for (size_t i = 0; i < index.len; ++i) {
                if (rows[i].timestamp_ms >= start && rows[i].timestamp_ms < stop)
                    assert(span.begin + n++ == i);
            }
            assert(span.end - span.begin == n);
        }
    }
    return 0;
}
