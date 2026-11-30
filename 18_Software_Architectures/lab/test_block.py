from datetime import datetime, timedelta, timezone
import unittest

from block import Ingest, MemoryRepository


class IngestTests(unittest.TestCase):
    def test_persists_threshold_decision_and_normalizes_timestamp(self):
        repo = MemoryRepository()
        clock = lambda: datetime(2026, 1, 1, 1, tzinfo=timezone(timedelta(hours=1)))
        use_case = Ingest(repo, clock, warning_at=80)
        self.assertEqual(use_case.record(" pump ", 79).state, "normal")
        warning = use_case.record("pump", 80)
        self.assertEqual(warning.state, "warning")
        self.assertEqual(warning.sensor, "pump")
        self.assertEqual(warning.at, datetime(2026, 1, 1, tzinfo=timezone.utc))
        self.assertIs(repo.observations[1], warning)

    def test_rejects_bad_input_and_naive_time_without_writing(self):
        repo = MemoryRepository()
        use_case = Ingest(repo, lambda: datetime(2026, 1, 1), warning_at=80)
        with self.assertRaisesRegex(ValueError, "sensor"):
            use_case.record("pump", True)
        with self.assertRaisesRegex(ValueError, "aware"):
            use_case.record("pump", 81)
        self.assertEqual(repo.observations, [])

    def test_persistence_error_never_reports_success(self):
        class OfflineRepository:
            def save(self, event):
                raise OSError("write failed")

        service = Ingest(OfflineRepository(), lambda: datetime.now(timezone.utc), warning_at=80)
        with self.assertRaisesRegex(OSError, "write failed"):
            service.record("pump", 81)
