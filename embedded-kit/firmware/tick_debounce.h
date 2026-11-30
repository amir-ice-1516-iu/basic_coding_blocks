#ifndef EB_TICK_DEBOUNCE_H
#define EB_TICK_DEBOUNCE_H

#include <stdbool.h>
#include <stdint.h>

/* Unsigned arithmetic survives a single wrap. Poll before a full tick period
 * can elapse since start. All units must be the same; avoid signed ticks. */
static inline bool eb_tick_elapsed(uint32_t now, uint32_t start, uint32_t delay)
{
    return (uint32_t)(now - start) >= delay;
}

typedef struct {
    uint32_t since, interval;
    bool stable, candidate;
} eb_debounce;

static inline eb_debounce eb_debounce_init(bool initial, uint32_t now, uint32_t interval)
{
    return (eb_debounce){.since = now, .interval = interval,
                         .stable = initial, .candidate = initial};
}

/* Return true on a stable transition (read d->stable for the new level).
 * Caller supplies periodic samples; unobserved edges cannot be detected.
 * Zero interval accepts the current sample immediately. */
static inline bool eb_debounce_update(eb_debounce *d, bool raw, uint32_t now)
{
    if (raw != d->candidate) {
        d->candidate = raw;
        d->since = now;
    }
    if (raw != d->stable && eb_tick_elapsed(now, d->since, d->interval)) {
        d->stable = raw;
        return true;
    }
    return false;
}
#endif
