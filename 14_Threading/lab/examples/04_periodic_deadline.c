/* Use absolute monotonic targets so per-iteration work does not shift the schedule. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <time.h>

void advance_deadline(struct timespec *deadline, long delta_ns)
{
    /* This helper assumes 0 <= delta_ns < 1e9 and a normal timespec. */
    deadline->tv_nsec += delta_ns;
    if (deadline->tv_nsec >= 1000000000L) {
        deadline->tv_nsec -= 1000000000L;
        ++deadline->tv_sec;
    }
}

static void *periodic(void *context)
{
    unsigned *count = context;
    struct timespec next;
    assert(clock_gettime(CLOCK_MONOTONIC, &next) == 0);
    for (unsigned i = 0; i < 3U; ++i) {
        advance_deadline(&next, 1000000L);
        int rc;
        do { rc = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next, NULL); } while (rc == EINTR);
        assert(rc == 0);
        ++*count;
    }
    return NULL;
}

int main(void)
{
    struct timespec wrap = {.tv_sec = 7, .tv_nsec = 999500000L};
    advance_deadline(&wrap, 1000000L);
    assert(wrap.tv_sec == 8 && wrap.tv_nsec == 500000L);
    unsigned ticks = 0;
    pthread_t thread;
    assert(pthread_create(&thread, NULL, periodic, &ticks) == 0);
    assert(pthread_join(thread, NULL) == 0 && ticks == 3U);
    puts("three absolute-deadline ticks");
}
