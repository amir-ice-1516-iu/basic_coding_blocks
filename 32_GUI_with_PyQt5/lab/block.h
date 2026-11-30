#ifndef LAB_QT_TELEMETRY_H
#define LAB_QT_TELEMETRY_H
#include <stddef.h>
#include <stdint.h>
/* Input is a snapshot of integer milli-Celsius values. Stale is a separate UI flag:
 * 0 = OK, 1 = warn, 2 = critical, -1 = invalid, -2 = index out of bounds.
 * No allocation and no ownership transfer. */
int telemetry_status_at(const int32_t *values, size_t count, size_t index);
#endif
