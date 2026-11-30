import io
import unittest

from block import filter_readings


class StreamingTests(unittest.TestCase):
    def process(self, data, **options):
        output, errors = io.StringIO(), io.StringIO()
        count = filter_readings(io.BytesIO(data), output, errors, **options)
        return count, output.getvalue(), errors.getvalue()

    def test_accepts_contiguous_records_and_last_line_without_newline(self):
        self.assertEqual(
            self.process(b'{"temp_mc":0,"extra":"drop"}\r\n{"temp_mc":-55}'),
            (0, '{"temp_mc":0}\n{"temp_mc":-55}\n', ""),
        )

    def test_does_not_echo_invalid_payloads_or_accept_bool(self):
        count, output, errors = self.process(
            b'{"temp_mc":true}\nPRIVATE\xff\n{"temp_mc":150001}\n'
        )
        self.assertEqual((count, output), (3, ""))
        self.assertIn("line 2: invalid reading", errors)
        self.assertNotIn("PRIVATE", errors)

    def test_ambiguous_json_is_rejected(self):
        count, output, _ = self.process(
            b'{"temp_mc":7,"temp_mc":8}\n{"temp_mc":8,"extra":NaN}\n'
        )
        self.assertEqual((count, output), (2, ""))

    def test_oversized_record_is_dropped_as_one_then_stream_recovers(self):
        self.assertEqual(
            self.process(b"x" * 200 + b'\n{"temp_mc":7}\n', max_line_bytes=16),
            (1, '{"temp_mc":7}\n', "line 1: record too long\n"),
        )

    def test_huge_last_record_without_newline(self):
        self.assertEqual(
            self.process(b"x" * 128, max_line_bytes=8),
            (1, "", "line 1: record too long\n"),
        )

    def test_rejects_invalid_limit(self):
        with self.assertRaises(ValueError):
            self.process(b"", max_line_bytes=0)


if __name__ == "__main__":
    unittest.main()
