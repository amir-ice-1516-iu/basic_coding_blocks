#include "block.h"
#include <stdatomic.h>
#include <stdio.h>

static void add(void *context)
{
    atomic_uint *total = context;
    (void)atomic_fetch_add_explicit(total, 1U, memory_order_relaxed);
}

int main(void)
{
    struct work_pool pool;
    atomic_uint total;
    atomic_init(&total, 0U);
    if (work_pool_init(&pool, 2, 4) != 0) return 1;
    int submitted = 0;
    while (submitted < 4 && work_pool_submit(&pool, add, &total) == 0)
        ++submitted;
    if (work_pool_shutdown(&pool) != 0) return 1;
    unsigned completed = atomic_load_explicit(&total, memory_order_relaxed);
    printf("completed=%u\n", completed);
    return submitted == 4 && completed == 4U ? 0 : 1;
}
