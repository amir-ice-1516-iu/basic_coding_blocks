#include "block.h"
#include <stdint.h>
#include <string.h>

int frame_init(frame_decoder *d, unsigned char *storage, size_t capacity)
{
    if (d == NULL || storage == NULL || capacity == 0u || capacity > UINT32_MAX) {
        return 0;
    }
    *d = (frame_decoder){ .storage = storage, .capacity = capacity };
    return 1;
}

static uint32_t length_field(const unsigned char *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static size_t smaller(size_t a, size_t b)
{
    return a < b ? a : b;
}

int frame_feed(frame_decoder *d, const unsigned char *chunk, size_t size,
               frame_consumer consume, void *context)
{
    if (d == NULL || d->closed || consume == NULL || (chunk == NULL && size != 0u)) {
        return 0;
    }
    while (size != 0u) {
        if (d->header_used < sizeof d->header) {
            size_t n = smaller(size, sizeof d->header - d->header_used);
            memcpy(d->header + d->header_used, chunk, n);
            d->header_used += n;
            chunk += n;
            size -= n;
            if (d->header_used != sizeof d->header) {
                break;
            }
            uint32_t declared = length_field(d->header);
            if (declared > d->capacity) {
                d->closed = 1;
                return 0;
            }
            d->expected = (size_t)declared;
        }
        size_t n = smaller(size, d->expected - d->used);
        if (n != 0u) {
            memcpy(d->storage + d->used, chunk, n);
            d->used += n;
            chunk += n;
            size -= n;
        }
        if (d->used == d->expected) {
            if (consume(context, d->storage, d->used) != 0) {
                d->closed = 1;
                return 0;
            }
            d->header_used = 0;
            d->used = 0;
            d->expected = 0;
        }
    }
    return 1;
}

int frame_finish(frame_decoder *d)
{
    if (d == NULL || d->closed) {
        return 0;
    }
    d->closed = 1;
    return d->header_used == 0u;
}
