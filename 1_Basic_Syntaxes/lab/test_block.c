#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "block.h"

int main(void)
{
    cb_poll_config cfg;
    assert(cb_poll_config_init(&cfg, 10, 1, 0));
    assert(cfg.period_us == UINT32_C(10000) && cfg.batch_size == 1 && !cfg.enabled);
    assert(cb_poll_config_init(&cfg, 60000, 256, 1));
    assert(cfg.period_us == UINT32_C(60000000) && cfg.batch_size == 256 && cfg.enabled);
    assert(!cb_poll_config_init(&cfg, 60001, 256, 1));
    assert(!cb_poll_config_init(&cfg, INT64_MAX, 256, 1));
    assert(!cb_poll_config_init(&cfg, 10, -1, 1));
    assert(!cb_poll_config_init(&cfg, 10, 1, 2));
    assert(!cb_poll_config_init(NULL, 10, 1, 0));
    assert(cfg.period_us == UINT32_C(60000000) && cfg.batch_size == 256 && cfg.enabled);
    puts("poll config boundaries passed");
    return 0;
}
