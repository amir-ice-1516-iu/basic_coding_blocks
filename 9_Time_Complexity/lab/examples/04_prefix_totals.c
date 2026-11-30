/* Precompute prefix sums for constant-time range totals. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static bool range_sum(const int64_t *prefix, size_t entries, size_t begin,
                      size_t end, int64_t *out)
{
    if (!prefix || !out || begin > end || end >= entries) return false;
    *out = prefix[end] - prefix[begin];
    return true;
}

int main(void)
{
    const int32_t sample[] = {-4, 7, 4, -1};
    int64_t prefix[5] = {0}, sum;
    for (size_t i = 0; i < 4; ++i) prefix[i + 1] = prefix[i] + sample[i];
    if (!range_sum(prefix, 5, 1, 3, &sum) || sum != 11 ||
        !range_sum(prefix, 5, 4, 4, &sum) || sum != 0 ||
        range_sum(prefix, 5, 2, 1, &sum) || range_sum(prefix, 5, 0, 5, &sum))
        return 1;
    puts("prefix sums answer each prepared range with one subtraction");
    return 0;
}
