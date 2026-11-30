#ifndef CB_INTERVAL_UNION_H
#define CB_INTERVAL_UNION_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct { uint64_t start, end; } cb_interval;

/* Validate and merge half-open timestamps in place. Empty windows are dropped;
 * adjacent windows merge. Success replaces *count and *total. On failure no
 * outputs or items change. Count/total must not alias items or each other. */
bool cb_intervals_merge(cb_interval *items, size_t *count, uint64_t *total);

#endif
