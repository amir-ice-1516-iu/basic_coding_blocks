#include "block.h"
#include <inttypes.h>
#include <stdio.h>

static int clock_now(void *context, int64_t *now)
{
    *now = *(const int64_t *)context;
    return 0;
}

static int save(void *context, const struct ingest_event *event)
{
    *(struct ingest_event *)context = *event;
    return 0;
}

int main(void)
{
    int64_t time = INT64_C(1700000000);
    struct ingest_event stored, output;
    struct ingest app = {80, clock_now, &time, save, &stored};
    struct ingest_result status = ingest_record(&app, 7, 85, &output);
    if (status.status != INGEST_OK) return 1;
    printf("sensor=%u %s time=%" PRId64 "\n", (unsigned)stored.sensor,
           stored.level == INGEST_WARNING ? "warning" : "normal", output.unix_s);
    return 0;
}
