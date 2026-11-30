#include "block.h"
#include <assert.h>
#include <limits.h>
#include <stddef.h>

int main(void)
{
    uint16_t word = 0, got = 0;
    for (unsigned shift = 0; shift < 16; ++shift) {
        for (unsigned width = 1; width <= 16 - shift; ++width) {
            uint32_t mask = (UINT32_C(1) << width) - 1u;
            uint16_t seed = UINT16_C(0xA55A);
            for (uint32_t value = 0; value <= mask; value += 1u + mask / 7u) {
                assert(cb_field_set(seed, shift, width, (uint16_t)value, &word));
                assert((((uint32_t)word ^ seed) & ~(mask << shift)) == 0);
                assert(cb_field_get(word, shift, width, &got) && got == value);
            }
        }
    }
    assert(cb_field_set(UINT16_MAX, 0, 16, 0, &word) && word == 0);
    assert(cb_field_set(0, 15, 1, 1, &word) && word == 0x8000);
    got = 42;
    assert(!cb_field_get(0, 1, 16, &got) && got == 42);
    assert(!cb_field_get(0, UINT_MAX, 0, &got) && got == 42);
    assert(!cb_field_set(0, 4, 3, 8, &got) && got == 42);
    assert(!cb_field_get(0, 0, 1, NULL));
    return 0;
}
