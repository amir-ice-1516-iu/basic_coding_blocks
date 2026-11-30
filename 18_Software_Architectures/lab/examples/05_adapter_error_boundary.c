/* Translate internal adapter results to stable public outcomes. */
#include "block.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>

enum request_status { REQUEST_ACCEPTED, REQUEST_BAD_INPUT, REQUEST_UNAVAILABLE };
enum request_status accept_reading(const struct ingest *service, uint16_t sensor, int32_t value)
{
    struct ingest_event joined;
    const struct ingest_result result = ingest_record(service, sensor, value, &joined);
    switch (result.status) {
    case INGEST_OK: return REQUEST_ACCEPTED;
    case INGEST_INVALID: return REQUEST_BAD_INPUT;
    case INGEST_CLOCK_ERROR:
    case INGEST_STORE_ERROR: return REQUEST_UNAVAILABLE;
    }
    return REQUEST_UNAVAILABLE;
}
static int clock_now(void *ctx, int64_t *s) { (void)ctx; *s = 9; return 0; }
static int store_offline(void *ctx, const struct ingest_event *e)
{
    (void)ctx; (void)e;
    return EIO;
}
int main(void)
{
    struct ingest service = {100, clock_now, NULL, store_offline, NULL};
    assert(accept_reading(&service, 0, 23) == REQUEST_BAD_INPUT);
    assert(accept_reading(&service, 7, 23) == REQUEST_UNAVAILABLE);
    puts("bad input stays separate from an unavailable adapter");
}
