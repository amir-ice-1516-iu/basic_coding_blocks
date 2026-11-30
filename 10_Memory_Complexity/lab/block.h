#ifndef CB_ROLLING_MEAN_H
#define CB_ROLLING_MEAN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct cb_window { int32_t *storage; size_t width, count, next; int64_t sum; };
struct cb_summary { size_t count; int64_t sum; };

/* Caller-owned storage; 1 <= width <= INT32_MAX. One owner, no heap. */
bool cb_window_init(struct cb_window *window, int32_t *storage, size_t width);
/* Output exact sum/count. Warm-up counts are smaller than width. */
bool cb_window_push(struct cb_window *window, int32_t sample, struct cb_summary *out);
#endif
