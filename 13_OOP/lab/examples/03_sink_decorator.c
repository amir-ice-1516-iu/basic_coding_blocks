/* Composition: count downstream failures without editing the reporter. */
#include "block.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>

struct measured_sink { reporter_sink_fn next; void *context; unsigned accepted, failed; };
int measured_publish(void *context, uint16_t sensor, int32_t reading)
{
    struct measured_sink *sink = context;
    if (!sink || !sink->next) return EINVAL;
    int status = sink->next(sink->context, sensor, reading);
    if (status == 0) ++sink->accepted;
    else ++sink->failed;
    return status;
}

static int downstream(void *context, uint16_t sensor, int32_t reading)
{
    (void)context;
    (void)sensor;
    return reading == 9 ? EIO : 0;
}

int main(void)
{
    struct measured_sink sink = {downstream, NULL, 0, 0};
    struct reporter reporter;
    assert(reporter_init(&reporter, 0, 10, measured_publish, &sink));
    assert(reporter_report(&reporter, 1, 7).status == REPORTER_OK);
    assert(reporter_report(&reporter, 1, 9).sink_error == EIO);
    assert(reporter_report(&reporter, 1, 11).status == REPORTER_INVALID);
    assert(sink.accepted == 1U && sink.failed == 1U);
    puts("sink decorator: one success, one failure, invalid event bypassed");
}
