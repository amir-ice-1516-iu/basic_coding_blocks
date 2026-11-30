#include "block.h"
#include <math.h>

static void le16(unsigned char *p, uint16_t v)
{
    p[0] = (unsigned char)(v & 255u);
    p[1] = (unsigned char)(v >> 8);
}

static void le32(unsigned char *p, uint32_t v)
{
    le16(p, (uint16_t)v);
    le16(p + 2, (uint16_t)(v >> 16));
}

int wav_write_tone(FILE *out, unsigned int sample_rate, double hertz,
                   uint32_t frames, double amplitude)
{
    if (out == NULL || sample_rate < 8000u || sample_rate > 48000u ||
        !(hertz > 0 && hertz < sample_rate / 2.0) ||
        !(amplitude >= 0 && amplitude <= 1) ||
        frames < 3u || frames > 10u * (uint32_t)sample_rate) {
        return 0;
    }
    unsigned char header[44] = {
        'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E',
        'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 1, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 16, 0,
        'd', 'a', 't', 'a', 0, 0, 0, 0
    };
    le32(header + 4, 36u + frames * 2u);
    le32(header + 24, sample_rate);
    le32(header + 28, (uint32_t)sample_rate * 2u);
    le32(header + 40, frames * 2u);
    if (fwrite(header, 1, sizeof header, out) != sizeof header) {
        return 0;
    }
    uint32_t fade = sample_rate / 200u;
    if (fade > (frames - 1u) / 2u) {
        fade = (frames - 1u) / 2u;
    }
    const double step = 6.2831853071795864769 * hertz / sample_rate;
    unsigned char pcm[512];
    size_t used = 0;
    for (uint32_t i = 0; i < frames; ++i) {
        uint32_t end = frames - 1u - i;
        uint32_t nearest = i < end ? i : end;
        double envelope = nearest < fade ? (double)nearest / fade : 1.0;
        long value = lround(sin(step * i) * (32767.0 * amplitude) * envelope);
        le16(pcm + used, (uint16_t)value);
        used += 2;
        if (used == sizeof pcm || i == frames - 1u) {
            if (fwrite(pcm, 1, used, out) != used) {
                return 0;
            }
            used = 0;
        }
    }
    return !ferror(out);
}
