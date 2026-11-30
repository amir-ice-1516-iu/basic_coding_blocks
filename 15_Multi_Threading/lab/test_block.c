#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <assert.h>
#include <errno.h>
#include <semaphore.h>
#include <stdatomic.h>

struct gate { sem_t entered, release; atomic_uint completed; };

static void wait_sem(sem_t *sem)
{
    int rc;
    do { rc = sem_wait(sem); } while (rc == -1 && errno == EINTR);
    assert(rc == 0);
}

static void blocked_work(void *context)
{
    struct gate *gate = context;
    assert(sem_post(&gate->entered) == 0);
    wait_sem(&gate->release);
    (void)atomic_fetch_add(&gate->completed, 1U);
}

int main(void)
{
    struct gate gate;
    atomic_init(&gate.completed, 0U);
    assert(sem_init(&gate.entered, 0, 0U) == 0);
    assert(sem_init(&gate.release, 0, 0U) == 0);
    struct work_pool pool;
    assert(work_pool_init(&pool, 0, 2) == EINVAL);
    assert(work_pool_init(&pool, 1, 1) == 0);
    assert(work_pool_submit(&pool, NULL, &gate) == EINVAL);
    assert(work_pool_submit(&pool, blocked_work, &gate) == 0);
    wait_sem(&gate.entered);
    assert(work_pool_submit(&pool, blocked_work, &gate) == 0);
    assert(work_pool_submit(&pool, blocked_work, &gate) == EAGAIN);
    assert(sem_post(&gate.release) == 0 && sem_post(&gate.release) == 0);
    assert(work_pool_shutdown(&pool) == 0);
    assert(atomic_load(&gate.completed) == 2U);
    assert(sem_destroy(&gate.entered) == 0 && sem_destroy(&gate.release) == 0);
    assert(work_pool_init(&pool, WORK_POOL_THREADS, WORK_POOL_QUEUE) == 0);
    assert(work_pool_shutdown(&pool) == 0);
    return 0;
}
