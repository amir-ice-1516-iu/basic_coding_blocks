#include "block.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static uint32_t decode(const unsigned char *b)
{
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) |
           ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

int main(void)
{
    FILE *wav = tmpfile();
    unsigned char bytes[3244];
    assert(wav != NULL);
    assert(!wav_write_tone(wav, 16000, 8000, 1600, 0.2));
    assert(!wav_write_tone(wav, 16000, NAN, 1600, 0.2));
    assert(!wav_write_tone(wav, 16000, 440, 2, 0.2));
    assert(!wav_write_tone(wav, 16000, 440, 160001, 0.2));
    assert(!wav_write_tone(wav, 16000, 440, 1600, NAN));
    assert(ftell(wav) == 0);
    assert(wav_write_tone(wav, 16000, 440, 1600, 0.2));
    assert(ftell(wav) == (long)sizeof bytes);
    rewind(wav);
    assert(fread(bytes, 1, sizeof bytes, wav) == sizeof bytes);
    assert(memcmp(bytes, "RIFF", 4) == 0 && decode(bytes + 4) == 3236);
    assert(memcmp(bytes + 8, "WAVEfmt ", 8) == 0 && decode(bytes + 16) == 16);
    assert(bytes[20] == 1 && bytes[22] == 1 && bytes[34] == 16);
    assert(decode(bytes + 24) == 16000 && decode(bytes + 28) == 32000);
    assert(memcmp(bytes + 36, "data", 4) == 0 && decode(bytes + 40) == 3200);
    assert(bytes[44] == 0 && bytes[45] == 0);
    assert(bytes[3242] == 0 && bytes[3243] == 0);
    unsigned int peak = 0;
    for (size_t i = 44; i < sizeof bytes; i += 2) {
        unsigned int raw = (unsigned int)bytes[i] | ((unsigned int)bytes[i + 1] << 8);
        unsigned int magnitude = raw < 32768u ? raw : 65536u - raw;
        if (magnitude > peak) {
            peak = magnitude;
        }
    }
    assert(peak >= 6500u && peak <= 6553u);
    assert(fclose(wav) == 0);
    puts("WAV fixture tests passed");
    return 0;
}
