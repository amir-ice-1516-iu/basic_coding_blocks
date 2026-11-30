/* Bound the backlog explicitly. In this policy a low-priority sample is dropped. */
#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <assert.h>
#include <errno.h>
#include <semaphore.h>
#include <stdio.h>

struct demo_state { sem_t available, started; unsigned completed; };
static void wait_on(sem_t *s)
{
    int rc;
    do { rc = sem_wait(s); } while (rc == -1 && errno == EINTR);
    assert(rc == 0);
}
static void read_sample(void *context)
{
    struct demo_state *state = context;
    assert(sem_post(&state->started) == 0);
    wait_on(&state->available);
    ++state->completed; /* Only one worker writes this counter. */
}
int main(void)
{
    struct demo_state state = {.completed = 0};
    assert(sem_init(&state.available, 0, 0U) == 0);
    assert(sem_init(&state.started, 0, 0U) == 0);
    struct work_pool pool;
    assert(work_pool_init(&pool, 1, 1) == 0);
    assert(work_pool_submit(&pool, read_sample, &state) == 0);
    wait_on(&state.started);
    assert(work_pool_submit(&pool, read_sample, &state) == 0);
    unsigned dropped = work_pool_submit(&pool, read_sample, &state) == EAGAIN ? 1U : 0U;
    assert(dropped == 1U);
    for (unsigned i = 0; i < 2U; ++i) assert(sem_post(&state.available) == 0);
    assert(work_pool_shutdown(&pool) == 0);
    assert(state.completed == 2U);
    assert(sem_destroy(&state.started) == 0 && sem_destroy(&state.available) == 0);
    printf("completed=%u dropped=%u\n", state.completed, dropped);
}
