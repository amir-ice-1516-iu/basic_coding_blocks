from io import BytesIO
import struct
import unittest
import wave

from block import tone_wav


class WaveTests(unittest.TestCase):
    def test_metadata_signal_and_taper(self):
        with wave.open(BytesIO(tone_wav(440, 0.1, amplitude=0.2)), "rb") as reader:
            self.assertEqual(reader.getnchannels(), 1)
            self.assertEqual(reader.getsampwidth(), 2)
            self.assertEqual(reader.getframerate(), 16_000)
            self.assertEqual(reader.getnframes(), 1600)
            self.assertEqual(reader.getcomptype(), "NONE")
            samples = struct.unpack("<1600h", reader.readframes(1600))
        self.assertEqual((samples[0], samples[-1]), (0, 0))
        self.assertLessEqual(max(map(abs, samples)), round(32_767 * 0.2))
        self.assertGreater(max(samples), 6000)
        self.assertLess(min(samples), -6000)

    def test_zero_amplitude_and_minimum_viable_duration(self):
        with wave.open(BytesIO(tone_wav(
            500, 3 / 8000, sample_rate=8000, amplitude=0,
        )), "rb") as reader:
            self.assertEqual(reader.readframes(3), b"\0" * 6)

    def test_invalid_ranges(self):
        for args in (
            (0, 0.1, 16_000, 0.2), (8000, 0.1, 16_000, 0.2),
            (440, 11, 16_000, 0.2), (440, 0.00001, 16_000, 0.2),
            (440, 0.1, 8000.0, 0.2), (440, 0.1, 16_000, float("nan")),
        ):
            with self.subTest(args=args), self.assertRaises(ValueError):
                tone_wav(*args[:2], sample_rate=args[2], amplitude=args[3])


if __name__ == "__main__":
    unittest.main()
