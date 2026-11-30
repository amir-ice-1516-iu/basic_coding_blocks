import unittest

from block import FrameDecoder, FramingError, encode_frame


class FramingTests(unittest.TestCase):
    def test_all_two_way_splits_preserve_frames(self):
        expected = [b"hello", b"", b"world"]
        wire = b"".join(encode_frame(msg, limit=5) for msg in expected)
        for i in range(len(wire) + 1):
            with self.subTest(boundary=i):
                decoder = FrameDecoder(limit=5)
                self.assertEqual(decoder.feed(wire[:i]) + decoder.feed(wire[i:]), expected)
                decoder.finish()

    def test_bad_length_closes_decoder(self):
        decoder = FrameDecoder(limit=5)
        with self.assertRaises(FramingError):
            decoder.feed(b"\x00\x00\x00\x06")
        with self.assertRaises(FramingError):
            decoder.feed(encode_frame(b"ok"))

    def test_unexpected_eof_header_and_body(self):
        wire = encode_frame(b"ready")
        for partial in (wire[:2], wire[:4], wire[:-1]):
            decoder = FrameDecoder()
            self.assertEqual(decoder.feed(partial), [])
            with self.assertRaises(FramingError):
                decoder.finish()

    def test_limit_is_validated_and_used(self):
        with self.assertRaises(ValueError):
            FrameDecoder(0)
        with self.assertRaises(FramingError):
            encode_frame(b"long", limit=3)


if __name__ == "__main__":
    unittest.main()
