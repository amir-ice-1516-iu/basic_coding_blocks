#ifndef EB_INGEST_H
#define EB_INGEST_H
#include <stdbool.h>
#include <stdint.h>

enum ingest_level { INGEST_NORMAL, INGEST_WARNING };
struct ingest_event {
    uint16_t sensor;
    int32_t value;
    int64_t unix_s;
    enum ingest_level level;
};

/* Clock/store adapters return zero on success, otherwise an adapter code.
 * Store receives a borrowed pointer valid only for this call. */
typedef int (*ingest_clock_fn)(void *context, int64_t *unix_s);
typedef int (*ingest_store_fn)(void *context, const struct ingest_event *event);
struct ingest {
    int32_t warning_at;
    ingest_clock_fn clock;
    void *clock_context;
    ingest_store_fn store;
    void *store_context;
};
enum ingest_status { INGEST_OK, INGEST_INVALID, INGEST_CLOCK_ERROR, INGEST_STORE_ERROR };
struct ingest_result { enum ingest_status status; int adapter_error; };

/* Call with a valid service and one caller at a time, unless both adapters
 * provide their own synchronization. On failure, out is unchanged. */
struct ingest_result ingest_record(const struct ingest *service, uint16_t sensor,
                                   int32_t value, struct ingest_event *out);
#endif
