#ifndef CB_TRACE_H
#define CB_TRACE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum cb_event { CB_START, CB_LINK_DOWN, CB_TIMEOUT, CB_RECOVERED };
struct cb_trace_item { uint64_t sequence, tick; enum cb_event event; };
struct cb_trace {
    struct cb_trace_item *storage;
    size_t capacity, oldest, used;
    uint64_t next_sequence, discarded;
};

/* Caller owns backing storage and serializes users. */
bool cb_trace_init(struct cb_trace *trace, struct cb_trace_item *storage, size_t capacity);
bool cb_trace_push(struct cb_trace *trace, uint64_t tick, enum cb_event event);
bool cb_trace_at(const struct cb_trace *trace, size_t index, struct cb_trace_item *out);
#endif
