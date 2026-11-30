#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { size_t calls; } sink;

static int collect(void *context, const unsigned char *bytes, size_t size)
{
    sink *state = context;
    const char *expected[] = {"ready", "", "ok"};
    assert(state->calls < 3u);
    assert(size == strlen(expected[state->calls]));
    assert(memcmp(bytes, expected[state->calls], size) == 0);
    ++state->calls;
    return 0;
}

static int reject(void *context, const unsigned char *bytes, size_t size)
{
    (void)context;
    (void)bytes;
    (void)size;
    return 1;
}

int main(void)
{
    const unsigned char wire[] = {
        0, 0, 0, 5, 'r', 'e', 'a', 'd', 'y',
        0, 0, 0, 0, 0, 0, 0, 2, 'o', 'k'
    };
    const unsigned char too_long[] = {0, 0, 0, 6};
    unsigned char storage[5];
    frame_decoder d;
    for (size_t i = 0; i <= sizeof wire; ++i) {
        sink state = {0};
        assert(frame_init(&d, storage, sizeof storage));
        assert(frame_feed(&d, wire, i, collect, &state));
        assert(frame_feed(&d, wire + i, sizeof wire - i, collect, &state));
        assert(frame_finish(&d));
        assert(state.calls == 3u);
    }
    assert(frame_init(&d, storage, sizeof storage));
    assert(!frame_feed(&d, too_long, sizeof too_long, reject, NULL));
    assert(!frame_finish(&d));
    for (size_t i = 1; i < 9u; ++i) {
        assert(frame_init(&d, storage, sizeof storage));
        assert(frame_feed(&d, wire, i, reject, NULL));
        assert(!frame_finish(&d));
    }
    assert(frame_init(&d, storage, sizeof storage));
    assert(!frame_feed(&d, wire, 9, reject, NULL));
    assert(!frame_feed(&d, wire, 9, reject, NULL));
    assert(!frame_init(&d, storage, 0));
    puts("stream framing tests passed");
    return 0;
}
