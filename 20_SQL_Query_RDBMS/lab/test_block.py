import sqlite3
import tempfile
import unittest
from contextlib import closing
from pathlib import Path

from block import ConflictingEvent, ensure_schema, record_event


class StoreTests(unittest.TestCase):
    def test_idempotency_survives_reopen_and_sql_chars_are_data(self):
        with tempfile.TemporaryDirectory() as directory:
            db = Path(directory) / "events.db"
            event_id = "node-'?--"
            with closing(sqlite3.connect(db)) as conn:
                ensure_schema(conn)
                with conn:
                    self.assertTrue(record_event(conn, event_id, b"\x00"))
            with closing(sqlite3.connect(db)) as conn:
                with conn:
                    self.assertFalse(record_event(conn, event_id, b"\x00"))
                with self.assertRaises(ConflictingEvent), conn:
                    record_event(conn, event_id, b"changed")
                self.assertEqual(conn.execute("SELECT COUNT(*) FROM events").fetchone()[0], 1)

    def test_conflict_rolls_back_caller_batch(self):
        with closing(sqlite3.connect(":memory:")) as conn:
            ensure_schema(conn)
            with conn:
                record_event(conn, "keep", b"A")
            with self.assertRaises(ConflictingEvent), conn:
                record_event(conn, "rollback", b"B")
                record_event(conn, "keep", b"different")
            self.assertEqual(
                conn.execute("SELECT event_id, payload FROM events").fetchall(),
                [("keep", b"A")],
            )

    def test_reject_invalid_input_before_insert(self):
        with closing(sqlite3.connect(":memory:")) as conn:
            ensure_schema(conn)
            for event_id, payload in (("", b""), ("ok", b"x" * 4097), ("ok", "str")):
                with self.subTest(event=event_id), self.assertRaises(ValueError):
                    record_event(conn, event_id, payload)
            self.assertEqual(conn.execute("SELECT COUNT(*) FROM events").fetchone()[0], 0)
