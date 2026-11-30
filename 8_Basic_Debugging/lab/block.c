#include "block.h"

bool cb_trace_init(struct cb_trace *trace, struct cb_trace_item *storage, size_t capacity)
{
    if (!trace) return false;
    *trace = (struct cb_trace){0};
    if (!storage || !capacity) return false;
    trace->storage = storage;
    trace->capacity = capacity;
    return true;
}

/* Both base and offset are below capacity; avoid size_t addition overflow. */
static size_t index_at(size_t base, size_t offset, size_t capacity)
{
    size_t tail_length = capacity - base;
    return offset < tail_length ? base + offset : offset - tail_length;
}

bool cb_trace_push(struct cb_trace *trace, uint64_t tick, enum cb_event event)
{
    if (!trace || trace->capacity == 0 || event < CB_START ||
        event > CB_RECOVERED || trace->next_sequence == UINT64_MAX) return false;
    if (trace->used != 0) {
        size_t previous = index_at(trace->oldest, trace->used - 1, trace->capacity);
        if (tick < trace->storage[previous].tick) return false;
    }
    size_t index;
    if (trace->used == trace->capacity) {
        index = trace->oldest;
        trace->oldest = index + 1 == trace->capacity ? 0 : index + 1;
        ++trace->discarded;
    } else {
        index = index_at(trace->oldest, trace->used, trace->capacity);
        ++trace->used;
    }
    trace->storage[index] = (struct cb_trace_item){trace->next_sequence++, tick, event};
    return true;
}

bool cb_trace_at(const struct cb_trace *trace, size_t index, struct cb_trace_item *out)
{
    if (!trace || !out || index >= trace->used) return false;
    *out = trace->storage[index_at(trace->oldest, index, trace->capacity)];
    return true;
}
