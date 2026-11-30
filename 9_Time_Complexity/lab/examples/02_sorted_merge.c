/* Merge sorted event streams in linear time. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static bool merge(const uint32_t *a, size_t a_len, const uint32_t *b, size_t b_len,
                  uint32_t *out, size_t capacity)
{
    if (a_len > capacity || b_len > capacity - a_len ||
        (!a && a_len) || (!b && b_len) || (!out && (a_len || b_len))) return false;
    size_t i = 0, j = 0, k = 0;
    while (i < a_len || j < b_len) {
        if (j == b_len || (i < a_len && a[i] <= b[j])) out[k++] = a[i++];
        else out[k++] = b[j++];
    }
    return true;
}

int main(void)
{
    const uint32_t a[] = {1, 2, 9}, b[] = {2, 6, 7}, expected[] = {1, 2, 2, 6, 7, 9};
    uint32_t out[6] = {99};
    if (merge(a, 3, b, 3, out, 5) || out[0] != 99 ||
        !merge(NULL, 0, NULL, 0, NULL, 0) || !merge(a, 3, b, 3, out, 6))
        return 1;
    for (size_t i = 0; i < 6; ++i) if (out[i] != expected[i]) return 1;
    puts("two sorted streams merged in one pass; ties preserved");
    return 0;
}
