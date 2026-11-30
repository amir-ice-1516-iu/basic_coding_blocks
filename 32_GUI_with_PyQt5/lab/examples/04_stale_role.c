/* Age is independent of value severity. Caller provides monotonic milliseconds. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static int is_stale(uint64_t measured_ms, uint64_t now_ms, uint64_t max_age_ms)
{
    return now_ms < measured_ms || now_ms - measured_ms >= max_age_ms;
}
int main(void)
{
    assert(!is_stale(10, 109, 100));
    assert(is_stale(10, 110, 100) && is_stale(10, 9, 100));
    puts("Age crossed stale threshold; render a stale marker");
    return 0;
}
