#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { CAPACITY = 4 };
struct fifo { size_t first, count; uint8_t entries[CAPACITY]; };

static bool push(struct fifo *q, uint8_t sample)
{
    if (q->count == CAPACITY) return false;
    q->entries[(q->first + q->count) % CAPACITY] = sample;
    ++q->count;
    return true;
}

static bool pop(struct fifo *q, uint8_t *out)
{
    if (!q->count) return false;
    *out = q->entries[q->first];
    q->first = (q->first + 1) % CAPACITY;
    --q->count;
    return true;
}

int main(void)
{
    struct fifo samples = {0};
    uint8_t out = 7;
    if (pop(&samples, &out) || out != 7) return 1;
    for (unsigned i = 0; i < CAPACITY; ++i)
        if (!push(&samples, (uint8_t)i)) return 1;
    if (push(&samples, 9) || !pop(&samples, &out) || out != 0 || !push(&samples, 9))
        return 1;
    for (unsigned i = 1; i < CAPACITY; ++i)
        if (!pop(&samples, &out) || out != (uint8_t)i) return 1;
    if (!pop(&samples, &out) || out != 9 || pop(&samples, &out)) return 1;
    puts("fixed FIFO: reject on full, preserve order across wrap");
    return 0;
}
