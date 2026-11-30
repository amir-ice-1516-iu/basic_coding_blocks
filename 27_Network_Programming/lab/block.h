#ifndef C_BLOCKS_FRAME_H
#define C_BLOCKS_FRAME_H
#include <stddef.h>

/* One decoder per trusted/authorized stream, single-threaded. Keep its
 * caller-owned storage valid and nonaliasing with input chunks. */
typedef struct {
    unsigned char *storage;
    size_t capacity;
    size_t expected;
    size_t used;
    size_t header_used;
    unsigned char header[4];
    int closed;
} frame_decoder;

/* Bytes are borrowed only for this call. Nonzero aborts and closes decoder.
 * The callback must not call back into or modify the same decoder. */
typedef int (*frame_consumer)(void *context, const unsigned char *bytes, size_t size);

int frame_init(frame_decoder *d, unsigned char *storage, size_t capacity);
/* 1 succeeds; 0 signals bad input, oversized length or callback failure. */
int frame_feed(frame_decoder *d, const unsigned char *chunk, size_t size,
               frame_consumer consume, void *context);
/* Signal end of stream; 0 means incomplete frame or already closed. */
int frame_finish(frame_decoder *d);
#endif
