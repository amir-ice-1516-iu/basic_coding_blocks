#ifndef CB_POLL_CONFIG_H
#define CB_POLL_CONFIG_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t period_us;
    uint16_t batch_size;
    bool enabled;
} cb_poll_config;

/* Convert ms to us and reject invalid inputs. On failure *out is untouched. */
bool cb_poll_config_init(cb_poll_config *out, int64_t period_ms,
                         int64_t batch_size, int enabled);

#endif
