#include "block.h"
#include <assert.h>
int main(void)
{
    const int32_t v[] = {-55001, -55000, 69999, 70000, 84999, 85000, 150000, 150001};
    const int expected[] = {-1, 0, 0, 1, 1, 2, 2, -1};
    const size_t n = sizeof v / sizeof v[0];
    for (size_t i = 0; i < n; ++i) { assert(telemetry_status_at(v, n, i) == expected[i]); }
    assert(telemetry_status_at(v, n, n) == -2);
    assert(telemetry_status_at(NULL, 1, 0) == -1);
    assert(telemetry_status_at(NULL, 0, 0) == -2);
    return 0;
}
