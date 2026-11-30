/* Avoid contention: each worker accumulates locally, the owner reduces. */
#include "block.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

struct chunk { const int *data; size_t count; int64_t sum; };
static void accumulate(void *context)
{
    struct chunk *job = context;
    int64_t sum = 0;
    /* Inputs and chunk size are bounded by caller, so int64_t cannot overflow. */
    for (size_t i = 0; i < job->count; ++i) sum += job->data[i];
    job->sum = sum;
}
int main(void)
{
    const int data[] = {1, 2, 3, 4, 5, 6};
    struct chunk chunks[] = {{data, 3, 0}, {data + 3, 3, 0}};
    struct work_pool pool;
    assert(work_pool_init(&pool, 2, 2) == 0);
    assert(work_pool_submit(&pool, accumulate, &chunks[0]) == 0);
    assert(work_pool_submit(&pool, accumulate, &chunks[1]) == 0);
    assert(work_pool_shutdown(&pool) == 0);
    assert(chunks[0].sum + chunks[1].sum == 21);
    puts("two local sums merge to 21");
}
