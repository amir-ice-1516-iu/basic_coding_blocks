import unittest

from block import Event, FlightRecorder


class FlightRecorderTests(unittest.TestCase):
    def test_ring_overwrite_and_snapshot_order(self):
        recorder = FlightRecorder(2, iter((100, 101, 102, 104)).__next__)
        recorder.record(Event.START)
        snapshot = recorder.snapshot()
        recorder.record(Event.LINK_DOWN)
        recorder.record(Event.RECOVERED)
        self.assertEqual([(x.seq, x.offset_ns) for x in recorder.snapshot()], [(1, 2), (2, 4)])
        self.assertEqual(snapshot[0].event, Event.START)
        self.assertEqual(recorder.discarded, 1)

    def test_bad_code_and_clock_do_not_mutate_existing_entries(self):
        recorder = FlightRecorder(2, iter((100, 101, 100)).__next__)
        recorder.record(Event.START)
        snapshot = recorder.snapshot()
        with self.assertRaises(ValueError):
            recorder.record("secret payload")
        with self.assertRaises(ValueError):
            recorder.record(Event.SAMPLE_OK)
        self.assertEqual(snapshot, recorder.snapshot())

    def test_same_tick_can_hold_two_events(self):
        recorder = FlightRecorder(2, lambda: 7)
        a = recorder.record(Event.LINK_DOWN)
        b = recorder.record(Event.TIMEOUT)
        self.assertEqual((a.offset_ns, b.offset_ns, a.seq, b.seq), (0, 0, 0, 1))

    def test_capacity_validation(self):
        for value in (0, -1, True):
            with self.subTest(value=value), self.assertRaises(ValueError):
                FlightRecorder(value)
