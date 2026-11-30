/* For one standalone metric, compare-and-exchange avoids a lost winner. */
#include <assert.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>

void keep_max(atomic_uint *value, unsigned candidate)
{
    unsigned old = atomic_load_explicit(value, memory_order_relaxed);
    while (old < candidate &&
           !atomic_compare_exchange_weak_explicit(value, &old, candidate,
                                                  memory_order_relaxed,
                                                  memory_order_relaxed)) {
        /* Failure refreshes old; recheck it before retrying. */
    }
}
struct update { atomic_uint *target; unsigned number; };
static void *record(void *context)
{
    struct update *u = context;
    keep_max(u->target, u->number);
    return NULL;
}
int main(void)
{
    atomic_uint max;
    atomic_init(&max, 0U);
    struct update values[] = {{&max, 100U}, {&max, 91U}};
    pthread_t threads[2];
    for (unsigned i = 0; i < 2U; ++i) assert(pthread_create(&threads[i], NULL, record, &values[i]) == 0);
    for (unsigned i = 0; i < 2U; ++i) assert(pthread_join(threads[i], NULL) == 0);
    assert(atomic_load(&max) == 100U);
    puts("atomic peak remains 100");
}
