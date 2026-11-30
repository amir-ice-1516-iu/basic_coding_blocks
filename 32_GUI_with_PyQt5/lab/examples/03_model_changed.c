/* Compute a contiguous dirty row envelope for a fixed-size table model. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static int dirty_rows(const int32_t *before, const int32_t *after, size_t n,
                      size_t *first, size_t *last)
{
    size_t begin = n;
    for (size_t i = 0; i < n; ++i) {
        if (before[i] == after[i]) { continue; }
        if (begin == n) { *first = begin = i; }
        *last = i;
    }
    return begin != n;
}
int main(void)
{
    const int32_t a[] = {10, 20, 30, 40, 50}, b[] = {10, 21, 30, 39, 50};
    size_t first = 0, last = 0;
    assert(!dirty_rows(a, a, 5, &first, &last));
    assert(dirty_rows(a, b, 5, &first, &last) && first == 1 && last == 3);
    printf("Notify inclusive rows %zu through %zu\n", first, last);
    return 0;
}
