#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { MAX_TIMERS = 4 };
struct timers { uint32_t key[MAX_TIMERS]; size_t used; };

/* Ordered by ordinary uint32_t value, not wrapping tick order. */
static bool schedule(struct timers *q, uint32_t deadline)
{
    if (q->used == MAX_TIMERS) return false;
    size_t i = q->used++;
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (q->key[parent] <= deadline) break;
        q->key[i] = q->key[parent];
        i = parent;
    }
    q->key[i] = deadline;
    return true;
}

static bool take_first(struct timers *q, uint32_t *out)
{
    if (!q->used) return false;
    *out = q->key[0];
    uint32_t last = q->key[--q->used];
    size_t i = 0;
    while (2 * i + 1 < q->used) {
        size_t child = 2 * i + 1;
        if (child + 1 < q->used && q->key[child + 1] < q->key[child]) ++child;
        if (last <= q->key[child]) break;
        q->key[i] = q->key[child];
        i = child;
    }
    q->key[i] = last;
    return true;
}

int main(void)
{
    struct timers q = {0};
    uint32_t value = 0;
    if (!schedule(&q, 40) || !schedule(&q, 10) || !schedule(&q, 20) ||
        !schedule(&q, 10) || schedule(&q, 1)) return 1;
    const uint32_t expected[] = {10, 10, 20, 40};
    for (size_t i = 0; i < MAX_TIMERS; ++i)
        if (!take_first(&q, &value) || value != expected[i]) return 1;
    if (take_first(&q, &value)) return 1;
    puts("min heap: serve the smallest key first, no heap allocation");
    return 0;
}
