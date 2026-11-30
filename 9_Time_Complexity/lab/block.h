#ifndef CB_TIME_INDEX_H
#define CB_TIME_INDEX_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct cb_sample { uint64_t timestamp_ms; int32_t value; };
struct cb_time_index { const struct cb_sample *rows; size_t len; };
struct cb_span { size_t begin, end; };

/* O(n) validation. Rows must remain alive, sorted and unchanged. */
bool cb_index_init(struct cb_time_index *index, const struct cb_sample *rows, size_t len);

/* O(log n) search. Return indexes for timestamps in [start_ms, stop_ms). */
bool cb_index_range(const struct cb_time_index *index, uint64_t start_ms,
                    uint64_t stop_ms, struct cb_span *out);
#endif
