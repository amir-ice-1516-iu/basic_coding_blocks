#include "block.h"
#include <stdio.h>
int main(void)
{
    const int32_t snapshot[] = {24000, 70000, 89000, 320000};
    const size_t n = sizeof snapshot / sizeof snapshot[0];
    for (size_t row = 0; row < n; ++row) {
        printf("row %zu status=%d\n", row, telemetry_status_at(snapshot, n, row));
    }
    return 0;
}
