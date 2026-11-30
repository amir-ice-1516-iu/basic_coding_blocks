#ifndef EB_REPORTER_H
#define EB_REPORTER_H

#include <stdbool.h>
#include <stdint.h>

/* Called synchronously. The caller owns context for the reporter's lifetime. */
typedef int (*reporter_sink_fn)(void *context, uint16_t sensor, int32_t reading);

struct reporter {
    int32_t minimum;
    int32_t maximum;
    reporter_sink_fn sink;
    void *context;
};

enum reporter_status { REPORTER_OK, REPORTER_INVALID, REPORTER_SINK_FAILED };

struct reporter_result {
    enum reporter_status status;
    int sink_error; /* Original adapter code (only on REPORTER_SINK_FAILED). */
};

/* On false, out is unchanged. Keep the initialized struct private to the owner. */
bool reporter_init(struct reporter *out, int32_t minimum, int32_t maximum,
                   reporter_sink_fn sink, void *context);
struct reporter_result reporter_report(const struct reporter *r, uint16_t sensor,
                                       int32_t reading);

#endif
