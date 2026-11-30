#ifndef BCB_LOG_EVENT_H
#define BCB_LOG_EVENT_H
#include <stdio.h>
#include <time.h>

enum log_event { LOG_SAMPLE_OK, LOG_SAMPLE_TIMEOUT, LOG_SAMPLE_FAILED };

/* Write one ASCII TSV record. Pass a non-secret source id: 1-32 characters
   matching [A-Za-z0-9_-]. 'when' is UTC Unix wall time in seconds.
   Return 0, EINVAL on bad fields, EOVERFLOW on invalid time, or EIO if
   the stream reports an error. The caller owns the stream and flush policy. */
int log_write(FILE *stream, enum log_event event, const char *source,
              unsigned attempt, time_t when);

#endif
