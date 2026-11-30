# 28. Audio Programming: generate a PCM16 WAV fixture in C

![Audio settings become tapered PCM samples in a RIFF WAV stream.](lab/flow.svg)

**When to use it:** A firmware or Embedded Linux audio path needs repeatable
test input without a live microphone. PCM stores one numerical amplitude
per sample. WAV wraps samples with a container describing their format.

## Build and try

From this chapter, run:

```sh
make -C lab demo test
```

The demo prints `Generated 1600 PCM16 frames at 16000 Hz (3244 bytes total).`
The WAV goes to a temporary stream; it is not played, retained, or captured
from a device. The tests check the header and samples directly.

## Five runnable C examples

Run every example with `make -C lab examples`.

| # | Source | Reuse pattern |
|---|---|---|
| 01 | [WAV fixture writer](lab/demo.c) | Create deterministic PCM16 samples with a valid WAV header |
| 02 | [Sample saturation](lab/examples/02_pcm_saturation.c) | Convert normalized samples without numeric wraparound |
| 03 | [RMS level](lab/examples/03_rms_level.c) | Measure normalized signal energy |
| 04 | [Stereo interleave](lab/examples/04_stereo_interleave.c) | Pack planar channels into left/right frame order |
| 05 | [Stereo downmix](lab/examples/05_stereo_downmix.c) | Average stereo using a wider intermediate type |

None of the examples opens a microphone or plays a sound.

## Copy / adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c) and link `-lm` on
Linux. Call `wav_write_tone(out, sample_rate, hertz, frames, amplitude)`
with a binary output stream at the start of a new file. The output is
mono signed 16-bit PCM at 8–48 kHz, up to ten seconds, with a brief fade at
both ends. Frequency must be positive and below half the sample rate,
frame count must be at least three, and amplitude must be in `[0,1]`.
The caller should check both this function and `fclose` or `fflush`;
a write failure can leave a partial file. Use a temporary destination if
you need an atomic publish.

The fixture uses bounded working memory and explicit little-endian writes.
It is not a real-time playback engine, recording tool, audio codec, or
guarantee of acoustic volume. It needs floating-point math, so profile it
before using it on small or real-time targets. See the
[WAVE format notes](https://www.mmsp.ece.mcgill.ca/Documents/AudioFormats/WAVE/WAVE.html)
for the chunk layout.

**Try it:** Generate 0.25 seconds at 8 kHz. Predict the frame count, data
length and file length without playing it.
