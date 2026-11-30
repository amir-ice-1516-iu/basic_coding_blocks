import json
import logging
import unittest
from datetime import datetime, timedelta, timezone

from block import emit_event


class LoggingTests(unittest.TestCase):
    def setUp(self):
        self.logger = logging.getLogger("test_event_logging")

    def test_single_json_message_and_utc(self):
        time = datetime(2026, 1, 1, 1, tzinfo=timezone(timedelta(hours=1)))
        with self.assertLogs(self.logger, level="INFO") as captured:
            emit_event(self.logger, "sample_timeout", "meter_1", attempt=2, at=time)
        record, = captured.records
        self.assertEqual(record.levelno, logging.WARNING)
        line = record.getMessage()
        self.assertNotIn("\n", line)
        self.assertEqual(json.loads(line), {
            "ts": "2026-01-01T00:00:00Z", "event": "sample_timeout",
            "source": "meter_1", "attempt": 2,
        })

    def test_reject_newline_unknown_event_bad_attempt_and_naive_time(self):
        allowed = {"event": "sample_ok", "source": "meter_1", "attempt": 1}
        for override in (
            {"source": "meter\ninjected"}, {"event": "secret-text"},
            {"attempt": True}, {"attempt": 1001}, {"at": datetime(2026, 1, 1)},
        ):
            with self.subTest(override=override), self.assertNoLogs(self.logger, level="INFO"):
                with self.assertRaises(ValueError):
                    emit_event(self.logger, **(allowed | override))

    def test_severity_mapping(self):
        with self.assertLogs(self.logger, level="INFO") as captured:
            for event in ("sample_ok", "sample_timeout", "sample_failed"):
                emit_event(self.logger, event, "meter_1", attempt=1)
        self.assertEqual([record.levelno for record in captured.records],
                         [logging.INFO, logging.WARNING, logging.ERROR])
