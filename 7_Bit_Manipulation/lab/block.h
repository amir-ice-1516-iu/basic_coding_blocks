#ifndef CB_BIT_FIELD_H
#define CB_BIT_FIELD_H
#include <stdbool.h>
#include <stdint.h>

/* Unsigned 16-bit snapshots. On failure, do not change *out. */
bool cb_field_get(uint16_t word, unsigned shift, unsigned width, uint16_t *out);
bool cb_field_set(uint16_t word, unsigned shift, unsigned width,
                  uint16_t value, uint16_t *out);
#endif
