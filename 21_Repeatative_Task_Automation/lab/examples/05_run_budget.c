#include "block.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>

struct demo { uint64_t now, deadline; unsigned completed; };
static int clock_fn(void *p, uint64_t *out)
{
    *out = ((struct demo *)p)->now;
    return 0;
}
static int wait_fn(void *p, uint64_t deadline)
{
    ((struct demo *)p)->now = deadline;
    return 0;
}
static int bounded_job(void *p)
{
    struct demo *state = p;
    const uint64_t duration = 5;
    if (state->now >= state->deadline || duration > state->deadline - state->now)
        return ETIMEDOUT;
    ++state->completed;
    state->now += duration;
    return 0;
}
int main(void)
{
    struct demo state = {.deadline = 21};
    const int rc = periodic_run(10, 5, clock_fn, wait_fn, bounded_job, &state);
    printf("completed %u jobs before the budget refused a new job\n", state.completed);
    return rc != ETIMEDOUT || state.completed != 2;
}
