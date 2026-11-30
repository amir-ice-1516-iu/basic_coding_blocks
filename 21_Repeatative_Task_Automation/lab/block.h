#ifndef BCB_PERIODIC_H
#define BCB_PERIODIC_H
#include <stdint.h>

typedef int (*periodic_clock)(void *context, uint64_t *now_ns);
typedef int (*periodic_wait)(void *context, uint64_t deadline_ns);
typedef int (*periodic_job)(void *context);

/* Fixed grid, first execution immediately. Callbacks return zero or a
   positive error number. Return first error, EIO for early wait or a
   backward clock, EINVAL for invalid parameters, EOVERFLOW on overflow.
   Callbacks should share a monotonic clock and use bounded or cancellable I/O. */
int periodic_run(uint64_t period_ns, unsigned runs, periodic_clock clock,
                 periodic_wait wait_until, periodic_job job, void *context);

/* POSIX adapters using the same CLOCK_MONOTONIC time base. */
int periodic_monotonic(void *context, uint64_t *now_ns);
int periodic_sleep_until(void *context, uint64_t deadline_ns);

#endif
