#include "block.h"
#include <stddef.h>

static bool field_mask(unsigned shift, unsigned width, uint32_t *out)
{
    if (shift >= 16u || width == 0u || width > 16u - shift) return false;
    *out = (UINT32_C(1) << width) - UINT32_C(1);
    return true;
}

bool cb_field_get(uint16_t word, unsigned shift, unsigned width, uint16_t *out)
{
    uint32_t mask;
    if (out == NULL || !field_mask(shift, width, &mask)) return false;
    *out = (uint16_t)(((uint32_t)word >> shift) & mask);
    return true;
}

bool cb_field_set(uint16_t word, unsigned shift, unsigned width,
                  uint16_t value, uint16_t *out)
{
    uint32_t mask;
    if (out == NULL || !field_mask(shift, width, &mask) || value > mask) return false;
    *out = (uint16_t)(((uint32_t)word & ~(mask << shift)) | ((uint32_t)value << shift));
    return true;
}
