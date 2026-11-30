import json
import math
import tempfile
import unittest
from pathlib import Path

from blocks.atomic_json import write_json_atomic
from blocks.line_framer import LineFramer
from blocks.retry import retry


class AtomicJsonTests(unittest.TestCase):
    def test_create_and_replace(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "snapshot.json"
            write_json_atomic(path, {"label": "বাংলা"})
            self.assertEqual(json.loads(path.read_text(encoding="utf-8")), {"label": "বাংলা"})
            write_json_atomic(path, {"ok": True})
            self.assertEqual(json.loads(path.read_text(encoding="utf-8")), {"ok": True})

    def test_invalid_value_preserves_target_and_cleans_temp(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "snapshot.json"
            write_json_atomic(path, {"ok": True})
            original = path.read_bytes()
            for value in ({"x": object()}, {"x": math.nan}):
                with self.assertRaises((TypeError, ValueError)):
                    write_json_atomic(path, value)
                self.assertEqual(path.read_bytes(), original)
                self.assertEqual(list(Path(directory).iterdir()), [path])


class RetryTests(unittest.TestCase):
    def test_retry_then_success_with_capped_backoff(self):
        steps = iter([False, False, False, True])
        delays = []

        def operation():
            if not next(steps):
                raise TimeoutError("temporary")
            return 42

        self.assertEqual(retry(operation, retry_on=(TimeoutError,), attempts=4,
                               initial_delay=1, max_delay=2, sleep=delays.append), 42)
        self.assertEqual(delays, [1, 2, 2])

    def test_exhaustion_preserves_exception_and_does_not_sleep_after_last(self):
        error = TimeoutError("temporary")
        delays = []

        def fail():
            raise error

        with self.assertRaises(TimeoutError) as raised:
            retry(fail, retry_on=(TimeoutError,), attempts=2, sleep=delays.append)
        self.assertIs(raised.exception, error)
        self.assertEqual(delays, [0.25])

    def test_non_retryable_error_propagates(self):
        def fail():
            raise ValueError("bad input")

        with self.assertRaisesRegex(ValueError, "bad input"):
            retry(fail, retry_on=(TimeoutError,), sleep=lambda _: self.fail("slept"))

    def test_invalid_configuration(self):
        for config in ({"attempts": 0}, {"initial_delay": math.nan}, {"max_delay": -1}):
            with self.assertRaises(ValueError):
                retry(lambda: None, retry_on=(TimeoutError,), **config)


class FramerTests(unittest.TestCase):
    def test_split_crlf_incremental_order_and_empty_line(self):
        framer = LineFramer()
        self.assertEqual(framer.feed(b"ABC\r"), [])
        self.assertEqual(framer.feed(b"\n\nDE"), [b"ABC", b""])
        self.assertEqual(framer.feed(b"F\nOK\n"), [b"DEF", b"OK"])

    def test_oversize_recovery_same_chunk_and_exact_limit(self):
        framer = LineFramer(3)
        self.assertEqual(framer.feed(b"abcd"), [])
        self.assertEqual(framer.feed(b"ef\nxyz\n"), [b"xyz"])
        self.assertEqual(framer.dropped_lines, 1)

    def test_disconnect_discards_fragment(self):
        framer = LineFramer()
        framer.feed(b"old")
        framer.reset()
        self.assertEqual(framer.feed(b"new\n"), [b"new"])

    def test_invalid_capacity(self):
        with self.assertRaises(ValueError):
            LineFramer(0)


if __name__ == "__main__":
    unittest.main()
