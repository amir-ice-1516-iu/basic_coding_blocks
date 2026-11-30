#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { SLOTS = 4 };
struct pool { uint8_t occupancy; uint32_t payload[SLOTS]; };

static bool acquire(struct pool *p, unsigned *out)
{
    for (unsigned i = 0; i < SLOTS; ++i) {
        uint8_t bit = (uint8_t)(1u << i);
        if ((p->occupancy & bit) != 0u) continue;
        p->occupancy |= bit;
        p->payload[i] = 0;
        *out = i;
        return true;
    }
    return false;
}

/* This short-lived index API does not protect reuse against stale handles. */
static bool release(struct pool *p, unsigned i)
{
    if (i >= SLOTS) return false;
    uint8_t bit = (uint8_t)(1u << i);
    if ((p->occupancy & bit) == 0u) return false;
    p->occupancy &= (uint8_t)~bit;
    return true;
}

int main(void)
{
    struct pool pool = {0};
    unsigned index = 0;
    for (unsigned i = 0; i < SLOTS; ++i)
        if (!acquire(&pool, &index) || index != i) return 1;
    pool.payload[1] = 99;
    if (acquire(&pool, &index) || !release(&pool, 1) || release(&pool, 1) ||
        release(&pool, SLOTS) || !acquire(&pool, &index) || index != 1 ||
        pool.payload[1] != 0) return 1;
    puts("slot pool: bounded acquisition, rejects double release, clears on reuse");
    return 0;
}
