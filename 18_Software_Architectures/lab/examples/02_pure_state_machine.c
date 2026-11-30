/* Pure decision: external code owns clocks and actuators. */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

enum health { HEALTHY, DEGRADED, FAILED };
enum health next_health(enum health previous, bool sample_ok, bool acknowledged)
{
    if (previous == FAILED) return sample_ok && acknowledged ? HEALTHY : FAILED;
    if (sample_ok) return HEALTHY;
    return previous == DEGRADED ? FAILED : DEGRADED;
}
int main(void)
{
    enum health current = next_health(HEALTHY, false, false);
    assert(current == DEGRADED);
    current = next_health(current, false, false);
    assert(current == FAILED && next_health(current, true, false) == FAILED);
    assert(next_health(current, true, true) == HEALTHY);
    puts("two misses latch failure; a healthy acknowledged sample recovers");
}
