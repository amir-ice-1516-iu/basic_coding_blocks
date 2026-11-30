#include "block.h"
#include <stddef.h>

int alarm_step(int was_alarm, int has_sample, int32_t milli_c,
               int32_t clear_below, int32_t trip_at, int *next_alarm)
{
    enum { minimum = -100000, maximum = 250000 };
    if (next_alarm == NULL || (was_alarm != 0 && was_alarm != 1) ||
        (has_sample != 0 && has_sample != 1) ||
        clear_below < minimum || trip_at > maximum || clear_below >= trip_at) {
        return PRESENTER_BAD_CONFIG;
    }
    if (!has_sample || milli_c < minimum || milli_c > maximum) {
        *next_alarm = was_alarm;
        return PRESENTER_BAD_SAMPLE;
    }
    *next_alarm = milli_c >= trip_at || (was_alarm && milli_c >= clear_below);
    return PRESENTER_OK;
}
