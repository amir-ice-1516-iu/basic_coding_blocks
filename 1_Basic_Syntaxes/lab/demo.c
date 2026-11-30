#include "block.h"

#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    cb_poll_config config;
    if (!cb_poll_config_init(&config, 250, 8, 1)) {
        fputs("Invalid configuration; polling not started\n", stderr);
        return 1;
    }
    printf("period_us=%" PRIu32 ", batch_size=%u, enabled=%s\n",
           config.period_us, (unsigned)config.batch_size,
           config.enabled ? "yes" : "no");
    return 0;
}
