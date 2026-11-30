#include "block.h"
int telemetry_status_at(const int32_t *values, size_t count, size_t index)
{
    if (index >= count) { return -2; }
    if (!values) { return -1; }
    const int32_t value = values[index];
    if (value < -55000 || value > 150000) { return -1; }
    if (value >= 85000) { return 2; }
    if (value >= 70000) { return 1; }
    return 0;
}
