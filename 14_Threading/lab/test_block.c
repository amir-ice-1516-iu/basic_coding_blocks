#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <assert.h>
#include <errno.h>
#include <time.h>

static int worker_job(const atomic_bool *stop, void *context)
{
    const struct timespec interval = {.tv_nsec = 1000000L};
    while (!atomic_load_explicit(stop, memory_order_relaxed))
        (void)nanosleep(&interval, NULL);
    return *(const int *)context;
}

int main(void)
{
    struct stop_worker worker = {0};
    int result = 0;
    int value = -17;
    assert(stop_worker_join(&worker, &result) == EINVAL);
    assert(stop_worker_start(&worker, NULL, &value) == EINVAL);
    for (int i = 0; i < 2; ++i) {
        assert(stop_worker_start(&worker, worker_job, &value) == 0);
        assert(stop_worker_start(&worker, worker_job, &value) == EBUSY);
        stop_worker_request(&worker);
        assert(stop_worker_join(&worker, &result) == 0 && result == value);
        assert(stop_worker_join(&worker, &result) == EINVAL);
    }
    return 0;
}
