/* Reuse a fixed pool and reject stale handles. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

enum { SLOTS = 2 };
struct handle { size_t index; uint32_t generation; };
struct item { int value; uint32_t generation; bool busy; };
struct pool { struct item items[SLOTS]; };

static bool acquire(struct pool *pool, int value, struct handle *out)
{
    if (!pool || !out) return false;
    for (size_t i = 0; i < SLOTS; ++i) {
        struct item *item = &pool->items[i];
        /* Retire a slot rather than let the generation wrap into a stale handle. */
        if (item->busy || item->generation == UINT32_MAX) continue;
        *item = (struct item){value, item->generation + 1, true};
        *out = (struct handle){i, item->generation};
        return true;
    }
    return false;
}

static struct item *resolve(struct pool *pool, struct handle h)
{
    if (!pool || h.index >= SLOTS) return NULL;
    struct item *item = &pool->items[h.index];
    return item->busy && item->generation == h.generation ? item : NULL;
}

static bool release(struct pool *pool, struct handle h)
{
    struct item *item = resolve(pool, h);
    if (!item) return false;
    item->busy = false;
    return true;
}

int main(void)
{
    struct pool p = {0};
    struct handle a, b, next;
    if (!acquire(&p, 7, &a) || !acquire(&p, 9, &b) ||
        acquire(&p, 10, &next) || resolve(&p, a)->value != 7 ||
        !release(&p, a) || release(&p, a) || !acquire(&p, 11, &next) ||
        next.index != a.index || resolve(&p, a) || !resolve(&p, next)) return 1;
    puts("full pool blocks admission; generation rejects an old handle after reuse");
    return 0;
}
