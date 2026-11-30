#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <stdio.h>
#include <time.h>

static int poll_until_stop(const atomic_bool *stop, void *context)
{
    (void)context;
    const struct timespec interval = {.tv_nsec = 1000000L};
    while (!atomic_load_explicit(stop, memory_order_relaxed))
        (void)nanosleep(&interval, NULL);
    return 7;
}

int main(void)
{
    struct stop_worker worker = {0};
    if (stop_worker_start(&worker, poll_until_stop, NULL) != 0) return 1;
    stop_worker_request(&worker);
    int result;
    if (stop_worker_join(&worker, &result) != 0) return 1;
    printf("worker joined: %d\n", result);
    return result == 7 ? 0 : 1;
}
