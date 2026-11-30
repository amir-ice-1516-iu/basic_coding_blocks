#include "block.h"
#include <stddef.h>

struct ingest_result ingest_record(const struct ingest *service, uint16_t sensor,
                                   int32_t value, struct ingest_event *out)
{
    if (service == NULL || service->clock == NULL || service->store == NULL ||
        sensor == 0 || out == NULL)
        return (struct ingest_result){INGEST_INVALID, 0};
    int64_t time = 0;
    int rc = service->clock(service->clock_context, &time);
    if (rc != 0) return (struct ingest_result){INGEST_CLOCK_ERROR, rc};

    struct ingest_event result = {
        sensor, value, time, value >= service->warning_at ? INGEST_WARNING : INGEST_NORMAL
    };
    rc = service->store(service->store_context, &result);
    if (rc != 0) return (struct ingest_result){INGEST_STORE_ERROR, rc};

    *out = result;
    return (struct ingest_result){INGEST_OK, 0};
}
