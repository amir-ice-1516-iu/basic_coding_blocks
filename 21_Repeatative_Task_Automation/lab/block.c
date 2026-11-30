#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <errno.h>
#include <stddef.h>
#include <time.h>

#define NS UINT64_C(1000000000)

int periodic_run(uint64_t period_ns, unsigned runs, periodic_clock clock,
                 periodic_wait wait_until, periodic_job job, void *context)
{
    if (period_ns == 0 || clock == NULL || wait_until == NULL || job == NULL)
        return EINVAL;
    if (runs == 0)
        return 0;
    uint64_t now;
    int err = clock(context, &now);
    if (err != 0)
        return err;
    uint64_t deadline = now;
    for (unsigned i = 0; i < runs; ++i) {
        if (now < deadline) {
            err = wait_until(context, deadline);
            if (err == 0)
                err = clock(context, &now);
            if (err != 0)
                return err;
            if (now < deadline)
                return EIO;
        }
        const uint64_t started = now;
        err = job(context);
        if (err != 0 || i + 1 == runs)
            return err;
        err = clock(context, &now);
        if (err != 0)
            return err;
        if (now < started)
            return EIO;
        if (deadline > UINT64_MAX - period_ns)
            return EOVERFLOW;
        deadline += period_ns;
        if (now > deadline) {
            const uint64_t phase = (now - deadline) % period_ns;
            const uint64_t advance = phase == 0 ? 0 : period_ns - phase;
            if (now > UINT64_MAX - advance)
                return EOVERFLOW;
            deadline = now + advance;
        }
    }
    return 0;
}

int periodic_monotonic(void *context, uint64_t *now_ns)
{
    (void)context;
    struct timespec ts;
    if (now_ns == NULL)
        return EINVAL;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
        return errno;
    if (ts.tv_sec < 0 || (uint64_t)ts.tv_sec > (UINT64_MAX - (uint64_t)ts.tv_nsec) / NS)
        return EOVERFLOW;
    *now_ns = (uint64_t)ts.tv_sec * NS + (uint64_t)ts.tv_nsec;
    return 0;
}

int periodic_sleep_until(void *context, uint64_t deadline_ns)
{
    (void)context;
    const uint64_t sec = deadline_ns / NS;
    const time_t seconds = (time_t)sec;
    if (seconds < 0 || (uint64_t)seconds != sec)
        return EOVERFLOW;
    const struct timespec deadline = {seconds, (long)(deadline_ns % NS)};
    int err;
    do {
        err = clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &deadline, NULL);
    } while (err == EINTR);
    return err;
}
