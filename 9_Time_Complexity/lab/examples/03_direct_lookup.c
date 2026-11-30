/* Use direct addressing for a dense device-ID range. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct descriptor { uint8_t channel; };
static const struct descriptor temperature = {7}, pressure = {10};
static const struct descriptor *const table[8] = {[1] = &temperature, [3] = &pressure};
static const struct descriptor *lookup(unsigned id)
{
    return id < sizeof(table) / sizeof(table[0]) ? table[id] : NULL;
}

int main(void)
{
    const struct descriptor *first = lookup(1), *second = lookup(3);
    if (!first || first->channel != 7 || !second || second->channel != 10 ||
        lookup(0) || lookup(7) || lookup(8)) return 1;
    puts("constant-time lookup for bounded IDs; gaps and invalid IDs differ from entries");
    return 0;
}
