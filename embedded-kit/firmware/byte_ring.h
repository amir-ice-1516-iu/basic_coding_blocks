#ifndef EB_BYTE_RING_H
#define EB_BYTE_RING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* One owner, or externally serialized access. No ISR/thread safety. */
typedef struct {
    uint8_t *storage;
    size_t capacity, head, tail, used;
} eb_byte_ring;

/* A zeroed ring is inert. Caller owns storage for the ring's lifetime. */
static inline bool eb_ring_init(eb_byte_ring *r, uint8_t *storage, size_t capacity)
{
    if (r == NULL) return false;
    *r = (eb_byte_ring){0};
    if (storage == NULL || capacity == 0) return false;
    r->storage = storage;
    r->capacity = capacity;
    return true;
}

/* Full: return false, preserve all previously queued bytes. */
static inline bool eb_ring_push(eb_byte_ring *r, uint8_t value)
{
    if (r == NULL || r->used == r->capacity) return false;
    r->storage[r->head] = value;
    if (++r->head == r->capacity) r->head = 0;
    ++r->used;
    return true;
}

/* Empty: return false without modifying *out. Do not alias ring storage. */
static inline bool eb_ring_pop(eb_byte_ring *r, uint8_t *out)
{
    if (r == NULL || out == NULL || r->used == 0) return false;
    *out = r->storage[r->tail];
    if (++r->tail == r->capacity) r->tail = 0;
    --r->used;
    return true;
}
#endif
