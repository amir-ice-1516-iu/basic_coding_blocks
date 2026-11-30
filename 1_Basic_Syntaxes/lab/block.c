#include "block.h"

#include <stddef.h>

enum {
    MIN_PERIOD_MS = 10,
    MAX_PERIOD_MS = 60000,
    MIN_BATCH = 1,
    MAX_BATCH = 256
};

bool cb_poll_config_init(cb_poll_config *out, int64_t period_ms,
                         int64_t batch_size, int enabled)
{
    if (out == NULL || period_ms < MIN_PERIOD_MS || period_ms > MAX_PERIOD_MS ||
        batch_size < MIN_BATCH || batch_size > MAX_BATCH ||
        (enabled != 0 && enabled != 1)) {
        return false;
    }

    /* Ranges are now narrow enough for the destination types and product. */
    const cb_poll_config valid = {
        .period_us = (uint32_t)period_ms * UINT32_C(1000),
        .batch_size = (uint16_t)batch_size,
        .enabled = enabled == 1
    };
    *out = valid;
    return true;
}
