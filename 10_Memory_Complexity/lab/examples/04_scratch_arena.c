/* Draw byte spans from bounded scratch storage. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct arena { uint8_t *data; size_t capacity, used; };
/* Byte scratch only; not guaranteed aligned/effective-typed for objects. */
static uint8_t *take_bytes(struct arena *a, size_t n)
{
    if (!a || !a->data || !n || a->used > a->capacity ||
        n > a->capacity - a->used) return NULL;
    uint8_t *result = a->data + a->used;
    a->used += n;
    return result;
}

int main(void)
{
    uint8_t storage[6];
    struct arena a = {storage, sizeof(storage), 0};
    if (take_bytes(&a, 4) != storage || take_bytes(&a, 3) || a.used != 4 ||
        take_bytes(&a, 2) != storage + 4 || take_bytes(&a, 1))
        return 1;
    a.used = 0; /* Invalidates every previous slice. */
    if (take_bytes(&a, 6) != storage || take_bytes(&a, 0)) return 1;
    puts("scratch lifetime ends at reset; failed allocation does not consume bytes");
    return 0;
}
