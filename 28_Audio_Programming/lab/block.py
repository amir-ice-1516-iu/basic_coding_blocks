"""Generate short mono PCM16 WAV fixtures without microphones or playback."""

from io import BytesIO
import math
import struct
import wave

_MAX_SECONDS = 10.0
_MAX_RATE_HZ = 48_000
_SAMPLE = struct.Struct("<h")


def tone_wav(
    frequency_hz: float, duration_s: float, *, sample_rate: int = 16_000,
    amplitude: float = 0.2,
) -> bytes:
    """Return a complete WAV file, with short fades to reduce cut clicks."""
    if type(sample_rate) is not int or not 8_000 <= sample_rate <= _MAX_RATE_HZ:
        raise ValueError("sample_rate must be an integer from 8000 to 48000")
    if not 0 < frequency_hz < sample_rate / 2:
        raise ValueError("frequency must be positive and below half the sample rate")
    if not 0 < duration_s <= _MAX_SECONDS:
        raise ValueError("duration must be positive and at most 10 seconds")
    if not 0 <= amplitude <= 1:
        raise ValueError("amplitude must be in [0, 1]")
    frames = round(sample_rate * duration_s)
    if frames < 3:
        raise ValueError("duration too short for at least three sample frames")

    pcm = bytearray(frames * _SAMPLE.size)
    fade_samples = max(1, min(round(sample_rate * 0.005), (frames - 1) // 2))
    phase_step = math.tau * frequency_hz / sample_rate
    level = amplitude * 32_767
    for i in range(frames):
        envelope = min(1.0, i / fade_samples, (frames - 1 - i) / fade_samples)
        sample = round(math.sin(phase_step * i) * level * envelope)
        _SAMPLE.pack_into(pcm, i * _SAMPLE.size, sample)

    output = BytesIO()
    with wave.open(output, "wb") as writer:
        writer.setparams((1, _SAMPLE.size, sample_rate, frames, "NONE", "not compressed"))
        writer.writeframes(pcm)
    return output.getvalue()


def main() -> None:
    data = tone_wav(440, 0.1)
    with wave.open(BytesIO(data), "rb") as reader:
        print(f"WAV: {reader.getnframes()} frames at {reader.getframerate()} Hz")
        print(f"Channels: {reader.getnchannels()}; bits: {reader.getsampwidth() * 8}")


if __name__ == "__main__":
    main()
