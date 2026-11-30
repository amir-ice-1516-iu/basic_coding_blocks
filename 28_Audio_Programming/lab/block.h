#ifndef C_BLOCKS_WAVE_H
#define C_BLOCKS_WAVE_H
#include <stdint.h>
#include <stdio.h>

/* Return 1 on success, 0 on bad arguments or writer failure. Stream must
 * be binary and positioned at file start. Caller checks flush/close. */
int wav_write_tone(FILE *out, unsigned int sample_rate, double hertz,
                   uint32_t frames, double amplitude);
#endif
