#ifndef C_BLOCKS_PRESENTER_H
#define C_BLOCKS_PRESENTER_H
#include <stdint.h>

enum {
    PRESENTER_OK = 1,
    PRESENTER_BAD_SAMPLE = 0,
    PRESENTER_BAD_CONFIG = -1
};

/* FFI-friendly ABI: pass millidegrees Celsius and a pointer to a C int.
 * On bad sample, writes the previous alarm to *next_alarm. On bad
 * configuration, leaves *next_alarm unchanged. */
int alarm_step(int was_alarm, int has_sample, int32_t milli_c,
               int32_t clear_below, int32_t trip_at, int *next_alarm);
#endif
