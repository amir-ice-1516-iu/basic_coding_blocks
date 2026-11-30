#include "block.h"
#include <stdio.h>

int main(void)
{
    FILE *wav = tmpfile();
    if (wav == NULL) {
        return 1;
    }
    int ok = wav_write_tone(wav, 16000, 440.0, 1600, 0.2);
    long size = ok ? ftell(wav) : -1;
    if (fclose(wav) != 0 || size < 0) {
        return 1;
    }
    printf("Generated 1600 PCM16 frames at 16000 Hz (%ld bytes total).\n", size);
    return size != 3244;
}
