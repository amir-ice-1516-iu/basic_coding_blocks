#include "block.h"
#include <assert.h>

struct fake_io {
    int clock_error, store_error;
    unsigned clock_calls, store_calls;
    struct ingest_event stored;
};
static int clock_fake(void *context, int64_t *now)
{
    struct fake_io *io = context;
    ++io->clock_calls;
    *now = 21;
    return io->clock_error;
}
static int store_fake(void *context, const struct ingest_event *event)
{
    struct fake_io *io = context;
    ++io->store_calls;
    if (io->store_error == 0) io->stored = *event;
    return io->store_error;
}
int main(void)
{
    struct fake_io io = {0};
    struct ingest service = {80, clock_fake, &io, store_fake, &io};
    struct ingest_event out = {0};
    assert(ingest_record(&service, 0, 79, &out).status == INGEST_INVALID);
    assert(io.clock_calls == 0 && io.store_calls == 0);
    assert(ingest_record(&service, 7, 79, &out).status == INGEST_OK);
    assert(out.level == INGEST_NORMAL && out.unix_s == 21);
    assert(ingest_record(&service, 7, 80, &out).status == INGEST_OK);
    assert(io.stored.level == INGEST_WARNING && out.level == INGEST_WARNING);
    io.clock_error = 5;
    struct ingest_result error = ingest_record(&service, 8, 99, &out);
    assert(error.status == INGEST_CLOCK_ERROR && error.adapter_error == 5);
    assert(io.store_calls == 2 && out.sensor == 7);
    io.clock_error = 0;
    io.store_error = -7;
    error = ingest_record(&service, 9, 99, &out);
    assert(error.status == INGEST_STORE_ERROR && error.adapter_error == -7 && out.sensor == 7);
    return 0;
}
