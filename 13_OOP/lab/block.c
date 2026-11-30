#include "block.h"
#include <stddef.h>

bool reporter_init(struct reporter *out, int32_t minimum, int32_t maximum,
                   reporter_sink_fn sink, void *context)
{
    if (out == NULL || sink == NULL || minimum > maximum) return false;
    *out = (struct reporter){minimum, maximum, sink, context};
    return true;
}

struct reporter_result reporter_report(const struct reporter *r, uint16_t sensor,
                                       int32_t reading)
{
    if (r == NULL || r->sink == NULL || r->minimum > r->maximum ||
        sensor == 0 || reading < r->minimum || reading > r->maximum)
        return (struct reporter_result){REPORTER_INVALID, 0};

    int err = r->sink(r->context, sensor, reading);
    return err == 0 ? (struct reporter_result){REPORTER_OK, 0}
                    : (struct reporter_result){REPORTER_SINK_FAILED, err};
}
