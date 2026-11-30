import unittest

from block import MAX_BYTES, Reading, decode_reading


class FormatTests(unittest.TestCase):
    def test_normalize_boundary_values(self):
        self.assertEqual(
            decode_reading(b'{"v":1,"device":"p_1","seq":4294967295,"value":-1000000000}'),
            Reading("p_1", 4294967295, -1e9),
        )

    def test_reject_malformed_or_non_utf8(self):
        for bad in (b"[]", b"{", b"\xff", b" " * (MAX_BYTES + 1), b"[" * 1500):
            with self.subTest(payload=bad[:10]), self.assertRaises(ValueError):
                decode_reading(bad)

    def test_reject_ambiguous_or_unbounded_fields(self):
        for bad in (
            b'{"v":1,"device":"a","seq":0,"value":1,"value":2}',
            b'{"v":1,"device":"a","seq":true,"value":1}',
            b'{"v":1,"device":"a","seq":0,"value":1e999}',
            b'{"v":1,"device":"a","seq":0,"value":NaN}',
            b'{"v":1,"device":"a","seq":-1,"value":1}',
            b'{"v":true,"device":"a","seq":0,"value":1}',
            b'{"v":2,"device":"a","seq":0,"value":1}',
            b'{"v":1,"device":"a/b","seq":0,"value":1}',
            b'{"v":1,"device":"a","seq":0,"value":1,"extra":0}',
        ):
            with self.subTest(payload=bad), self.assertRaises(ValueError):
                decode_reading(bad)
