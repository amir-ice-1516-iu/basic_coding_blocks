/* Return overflow before allocating or copying. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static bool buffer_size(size_t count, size_t item_size, size_t *bytes)
{
    if (!bytes || (item_size && count > SIZE_MAX / item_size)) return false;
    *bytes = count * item_size;
    return true;
}

int main(void)
{
    size_t bytes = 5;
    if (buffer_size(SIZE_MAX, 2, &bytes) || bytes != 5 ||
        !buffer_size(8, 512, &bytes) || bytes != 4096 ||
        !buffer_size(0, SIZE_MAX, &bytes) || bytes != 0 ||
        buffer_size(1, 1, NULL)) return 1;
    puts("overflow is rejected before performing the size multiplication");
    return 0;
}
