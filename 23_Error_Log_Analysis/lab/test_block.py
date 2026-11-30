import io
import json
import unittest

from block import Summary, summarize


def row(event="sample_ok", attempt=1):
    return json.dumps({"ts": "2026-01-01T00:00:00Z", "event": event,
                       "source": "sim", "attempt": attempt}).encode()


class SummaryTests(unittest.TestCase):
    def test_recovers_after_huge_line_and_counts_last_line_without_newline(self):
        source = io.BytesIO(b"x" * 1000 + b"\n" + row() + b"\n" + row("sample_failed"))
        result = summarize(source, max_line_bytes=128)
        self.assertEqual(result, Summary({"sample_failed": 1, "sample_ok": 1}, 1))

    def test_duplicate_fields_bad_utf8_unknown_event_and_boolean(self):
        source = io.BytesIO(b"\n".join((row("unknown"), row(attempt=True), b"\xff",
                                        b'{"event":"sample_ok","event":"sample_failed"}',
                                        b"[" * 1500, row())))
        self.assertEqual(summarize(source), Summary({"sample_ok": 1}, 5))

    def test_boundary_and_blank_record(self):
        valid = row()
        self.assertEqual(summarize(io.BytesIO(valid + b"\n"), max_line_bytes=len(valid) + 1),
                         Summary({"sample_ok": 1}, 0))
        self.assertEqual(summarize(io.BytesIO(valid + b"\n\n"), max_line_bytes=len(valid)),
                         Summary({}, 2))

    def test_empty_and_bad_limit(self):
        self.assertEqual(summarize(io.BytesIO()), Summary({}, 0))
        for limit in (0, True, 1_100_000):
            with self.assertRaises(ValueError):
                summarize(io.BytesIO(), max_line_bytes=limit)
