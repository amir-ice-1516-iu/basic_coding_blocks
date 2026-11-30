#include <stdint.h>
#include <stdio.h>

/* Return the first value >= key, otherwise count. Input must be sorted. */
static size_t lower_bound(const uint16_t *values, size_t count, uint16_t key)
{
    size_t first = 0, past = count;
    while (first < past) {
        size_t mid = first + (past - first) / 2;
        if (values[mid] < key) first = mid + 1;
        else past = mid;
    }
    return first;
}

int main(void)
{
    const uint16_t calibration[] = {0, 11, 11, 19, 59};
    if (lower_bound(calibration, 5, 11) != 1 || lower_bound(calibration, 5, 15) != 3 ||
        lower_bound(calibration, 5, 100) != 5 || lower_bound(NULL, 0, 1) != 0) return 1;
    puts("binary lower bound: first duplicate, interior gap, end, and empty");
    return 0;
}
