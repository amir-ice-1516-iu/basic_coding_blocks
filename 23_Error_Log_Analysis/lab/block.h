#ifndef BCB_SUMMARIZE_LOG_H
#define BCB_SUMMARIZE_LOG_H
#include <stdint.h>
#include <stdio.h>

struct log_stats {
    uint64_t ok, timeout, failed, malformed;
};

/* Summarize a blocking binary stream of lesson 22 TSV records from the
   current position through EOF. Limits temporary storage to 96 bytes.
   Return zero and set out, or errno-style error and leave out unchanged. */
int log_summarize(FILE *stream, struct log_stats *out);

#endif
