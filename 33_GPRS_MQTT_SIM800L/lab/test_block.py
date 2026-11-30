import unittest
from block import Link, Stage


class LifecycleTests(unittest.TestCase):
    def test_normal_and_disconnect(self):
        link = Link()
        self.assertEqual(link.tick(0), ("attach_gprs",))
        self.assertEqual(link.event(10, "mqtt_ok", 1), ())
        self.assertEqual(link.event(20, "gprs_ok", 1), ("connect_mqtt",))
        self.assertEqual(link.event(30, "mqtt_ok", 1), ("link_ready",))
        self.assertEqual(link.stage, Stage.ONLINE)
        self.assertEqual(link.event(50, "failed", 1), ("close_link",))
        self.assertEqual(link.tick(1049), ())
        self.assertEqual(link.tick(1050), ("attach_gprs",))

    def test_stale_events_and_timeout_boundary(self):
        link = Link(timeout_ms=8, backoff_ms=4)
        link.tick(0)
        self.assertEqual(link.event(8, "gprs_ok", 1), ("close_link",))
        link.tick(12)
        self.assertEqual(link.event(13, "gprs_ok", 1), ())
        self.assertEqual(link.stage, Stage.GPRS)
        self.assertEqual(link.event(14, "gprs_ok", 2), ("connect_mqtt",))
        self.assertEqual(link.tick(22), ("close_link",))
        self.assertEqual(link.due_ms, 30)

    def test_backoff_cap(self):
        link = Link(timeout_ms=1, backoff_ms=2, max_backoff_ms=3)
        for now, gap in [(0, 2), (3, 3), (7, 3)]:
            self.assertEqual(link.tick(now), ("attach_gprs",))
            self.assertEqual(link.tick(now + 1), ("close_link",))
            self.assertEqual(link.due_ms, now + 1 + gap)

    def test_bad_config_clock_event(self):
        with self.assertRaises(ValueError):
            Link(backoff_ms=0)
        link = Link()
        link.tick(20)
        with self.assertRaises(ValueError):
            link.tick(19)
        with self.assertRaises(ValueError):
            link.event(20, "typo", 1)
