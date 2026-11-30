#include "block.h"
#include <stdio.h>

/* Validate denominator and exclude locally rejected input from the service ratio. */
static int error_ratio(const struct log_stats *s, double *out)
{
    const double errors = (double)s->failed + (double)s->timeout;
    const double total = (double)s->ok + errors;
    if (total == 0.0)
        return -1;
    *out = errors / total;
    return 0;
}

int main(void)
{
    const struct log_stats sample = {.ok = 8, .timeout = 1, .failed = 1, .malformed = 20};
    const struct log_stats empty = {0};
    double result;
    if (error_ratio(&empty, &result) != -1 || error_ratio(&sample, &result) != 0)
        return 1;
    printf("service errors: %.1f%% (rejections counted separately)\n", 100.0 * result);
    return result < 0.19 || result > 0.21;
}
