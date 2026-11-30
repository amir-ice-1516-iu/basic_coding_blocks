/* Count fixed-range status codes without nested scans. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

enum { BUCKETS = 8 };
struct tally { size_t count[BUCKETS]; size_t invalid; };
static bool histogram(const uint8_t *codes, size_t len, struct tally *out)
{
    if (!out || (!codes && len)) return false;
    *out = (struct tally){0};
    for (size_t i = 0; i < len; ++i) {
        if (codes[i] < BUCKETS) ++out->count[codes[i]];
        else ++out->invalid;
    }
    return true;
}

int main(void)
{
    const uint8_t codes[] = {7, 0, 3, 7, 255, 8};
    struct tally counts;
    if (!histogram(codes, sizeof(codes), &counts) || counts.count[7] != 2 ||
        counts.count[0] != 1 || counts.count[3] != 1 || counts.invalid != 2 ||
        !histogram(NULL, 0, &counts) || counts.invalid != 0 || counts.count[7] != 0)
        return 1;
    puts("fixed-range status histogram uses one pass and eight counter slots");
    return 0;
}
