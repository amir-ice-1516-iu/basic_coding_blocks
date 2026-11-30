#include "block.h"

bool cb_index_init(struct cb_time_index *index, const struct cb_sample *rows, size_t len)
{
    if (!index) return false;
    *index = (struct cb_time_index){0};
    if (!rows && len) return false;
    for (size_t i = 1; i < len; ++i) {
        if (rows[i - 1].timestamp_ms > rows[i].timestamp_ms) return false;
    }
    *index = (struct cb_time_index){rows, len};
    return true;
}

static size_t lower_bound(const struct cb_time_index *index, size_t left, uint64_t target)
{
    size_t right = index->len;
    while (left < right) {
        size_t middle = left + (right - left) / 2;
        if (index->rows[middle].timestamp_ms < target) left = middle + 1;
        else right = middle;
    }
    return left;
}

bool cb_index_range(const struct cb_time_index *index, uint64_t start_ms,
                    uint64_t stop_ms, struct cb_span *out)
{
    if (!index || !out || start_ms > stop_ms) return false;
    size_t begin = lower_bound(index, 0, start_ms);
    *out = (struct cb_span){begin, lower_bound(index, begin, stop_ms)};
    return true;
}
