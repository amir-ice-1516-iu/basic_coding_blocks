/* Set, clear and test only selected flags. */
#include <stdint.h>
#include <stdio.h>

enum { FLAG_READY = 1u << 0, FLAG_BUSY = 1u << 3, FLAG_FAULT = 1u << 7 };

static uint32_t update_flags(uint32_t word, uint32_t set, uint32_t clear)
{
    /* In overlapping masks, clearing wins by contract. */
    return (word | set) & ~clear;
}

int main(void)
{
    uint32_t word = FLAG_BUSY | FLAG_FAULT;
    word = update_flags(word, FLAG_READY, FLAG_BUSY);
    if ((word & (FLAG_READY | FLAG_FAULT)) != (FLAG_READY | FLAG_FAULT) ||
        (word & FLAG_BUSY) || update_flags(word, FLAG_FAULT, FLAG_FAULT) != FLAG_READY)
        return 1;
    puts("ready and fault preserved; busy cleared");
    return 0;
}
