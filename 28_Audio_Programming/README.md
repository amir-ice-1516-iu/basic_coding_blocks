# 28. Audio Programming: make a repeatable WAV fixture

![A sample rate and tone become tapered PCM samples, then a WAV file that can be inspected without playback.](lab/flow.svg)

Flow: Validate settings | Make PCM samples | Add WAV header | Inspect frame count

**When to use it:** You are testing the audio input path of an embedded
application and need repeatable bytes rather than a live microphone. PCM
means one numerical amplitude per sample. WAV wraps samples with metadata
such as how many samples are played per second.

## Run

From this topic folder:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo:

```text
WAV: 1600 frames at 16000 Hz
Channels: 1; bits: 16
```

## Copy / adapt

Copy [block.py](lab/block.py). `tone_wav(frequency_hz, duration_s, sample_rate=16000,
amplitude=0.2)` returns complete WAV bytes: one channel of 16-bit signed PCM
with a short fade-in and fade-out to avoid hard edge clicks. Frequency must
be below half the sample rate, the duration is capped at 10 seconds, and
amplitude must be between 0 and 1. Out-of-range values raise `ValueError`;
nonnumeric inputs may raise `TypeError`. The test decodes the actual WAV header
and PCM using the standard library rather than relying on a file extension.

No disk file, microphone, or speaker is required. The returned bytes grow
with duration; use bounded streaming buffers instead for long or live
recordings. Playback levels depend on the hardware and are not implied by
the numeric amplitude. A WAV container is not itself a compression codec.

**Try it:** Generate 0.25 seconds at 8 kHz. Predict the frame count and update
a test to check it without listening.
