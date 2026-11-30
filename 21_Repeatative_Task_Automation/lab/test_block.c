#include "block.h"
#include <assert.h>
#include <errno.h>
#include <stdbool.h>

struct fake {
    uint64_t now, duration, seen[4];
    unsigned count;
    bool early, fail;
};
static int clock_value(void *context, uint64_t *out)
{
    const struct fake *state = context;
    *out = state->now;
    return 0;
}
static int wait_until(void *context, uint64_t deadline)
{
    struct fake *state = context;
    state->now = deadline - (state->early ? 1u : 0u);
    return 0;
}
static int sample(void *context)
{
    struct fake *state = context;
    state->seen[state->count++] = state->now;
    state->now += state->duration;
    return state->fail ? ENOSPC : 0;
}
int main(void)
{
    struct fake state = {.duration = 15};
    assert(periodic_run(10, 3, clock_value, wait_until, sample, &state) == 0);
    assert(state.count == 3 && state.seen[0] == 0 && state.seen[1] == 20 && state.seen[2] == 40);
    state = (struct fake){.duration = 10};
    assert(periodic_run(10, 3, clock_value, wait_until, sample, &state) == 0);
    assert(state.seen[1] == 10 && state.seen[2] == 20);
    state = (struct fake){.early = true};
    assert(periodic_run(10, 3, clock_value, wait_until, sample, &state) == EIO && state.count == 1);
    state = (struct fake){.fail = true};
    assert(periodic_run(10, 0, clock_value, wait_until, sample, &state) == 0 && state.count == 0);
    assert(periodic_run(10, 3, clock_value, wait_until, sample, &state) == ENOSPC && state.count == 1);
    state = (struct fake){.now = UINT64_MAX - 1};
    assert(periodic_run(2, 2, clock_value, wait_until, sample, &state) == EOVERFLOW);
    uint64_t now;
    assert(periodic_monotonic(0, &now) == 0);
    assert(periodic_sleep_until(0, now) == 0);
    return 0;
}
