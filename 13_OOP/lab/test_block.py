import unittest
from dataclasses import FrozenInstanceError

from block import Event, MemorySink, ReadingReporter


class ReporterTests(unittest.TestCase):
    def test_boundaries_and_normalized_name(self):
        sink = MemorySink()
        service = ReadingReporter(sink, 0, 10)
        service.report(" id ", 0)
        service.report("id", 10)
        self.assertEqual(sink.events, [Event("id", 0), Event("id", 10)])
        with self.assertRaises(FrozenInstanceError):
            sink.events[0].reading = 3

    def test_invalid_input_never_reaches_sink(self):
        sink = MemorySink()
        service = ReadingReporter(sink, 0, 10)
        for sensor, value in [(" ", 2), ("id", True), ("id", 11), ("id", -1)]:
            with self.subTest(sensor=sensor, value=value):
                with self.assertRaises(ValueError):
                    service.report(sensor, value)
        self.assertEqual(sink.events, [])

    def test_sink_errors_are_not_hidden(self):
        class FailedSink:
            def publish(self, event):
                raise OSError("offline")

        with self.assertRaisesRegex(OSError, "offline"):
            ReadingReporter(FailedSink(), 0, 10).report("id", 5)

    def test_bad_interval(self):
        with self.assertRaises(ValueError):
            ReadingReporter(MemorySink(), 10, 0)
