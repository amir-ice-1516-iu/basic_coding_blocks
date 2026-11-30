/* Thread-local state is useful for counters, not for cross-thread data. */
#include <assert.h>
#include <pthread.h>
#include <stdio.h>

static _Thread_local unsigned sequence;

unsigned next_sequence(void) { return ++sequence; }

static void *job(void *context)
{
    unsigned *result = context;
    result[0] = next_sequence();
    result[1] = next_sequence();
    return NULL;
}

int main(void)
{
    unsigned worker_result[2] = {0};
    assert(next_sequence() == 1U);
    pthread_t worker;
    assert(pthread_create(&worker, NULL, job, worker_result) == 0);
    assert(pthread_join(worker, NULL) == 0);
    assert(worker_result[0] == 1U && worker_result[1] == 2U);
    assert(next_sequence() == 2U);
    puts("main and worker have independent sequences");
}
