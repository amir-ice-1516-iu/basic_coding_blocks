#include "block.h"
#include <assert.h>

struct spy { unsigned calls; uint16_t sensor; int32_t value; int error; };
static int store(void *context, uint16_t sensor, int32_t reading)
{
    struct spy *spy = context;
    ++spy->calls;
    spy->sensor = sensor;
    spy->value = reading;
    return spy->error;
}

int main(void)
{
    struct spy spy = {0};
    struct reporter r = {0};
    assert(!reporter_init(&r, 8, 0, store, &spy));
    assert(!r.sink);
    assert(reporter_init(&r, 0, 8, store, &spy));
    assert(reporter_report(&r, 1, 0).status == REPORTER_OK);
    assert(spy.value == 0 && spy.sensor == 1);
    assert(reporter_report(&r, 2, 8).status == REPORTER_OK);
    assert(spy.value == 8 && spy.sensor == 2);
    assert(reporter_report(&r, 0, 1).status == REPORTER_INVALID);
    assert(reporter_report(&r, 1, -1).status == REPORTER_INVALID);
    assert(reporter_report(&r, 1, 9).status == REPORTER_INVALID);
    assert(spy.calls == 2);
    spy.error = -13;
    struct reporter_result failed = reporter_report(&r, 4, 4);
    assert(failed.status == REPORTER_SINK_FAILED && failed.sink_error == -13);
    return 0;
}
