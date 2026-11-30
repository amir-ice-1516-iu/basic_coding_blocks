"""Idempotent inserts into a small SQLite telemetry store."""
import sqlite3


class ConflictingEvent(ValueError):
    """An event ID exists but points to different data."""


def ensure_schema(conn: sqlite3.Connection) -> None:
    """Install the minimal table. Use a migration system when it grows."""
    conn.execute("""
        CREATE TABLE IF NOT EXISTS events (
            event_id TEXT PRIMARY KEY NOT NULL,
            payload BLOB NOT NULL CHECK(typeof(payload) = 'blob')
        )
    """)


def record_event(conn: sqlite3.Connection, event_id: str, payload: bytes) -> bool:
    """Write one event: True if inserted, False for the same ID and bytes.

    Call inside a caller-owned transaction; this function never commits.
    """
    if not isinstance(event_id, str) or not 1 <= len(event_id) <= 128:
        raise ValueError("event ID length must be between 1 and 128")
    if not isinstance(payload, bytes) or len(payload) > 4096:
        raise ValueError("payload must be bytes no longer than 4096")
    cursor = conn.execute(
        "INSERT INTO events(event_id, payload) VALUES (?, ?) "
        "ON CONFLICT(event_id) DO NOTHING",
        (event_id, payload),
    )
    if cursor.rowcount == 1:
        return True
    prior = conn.execute(
        "SELECT payload FROM events WHERE event_id = ?", (event_id,)
    ).fetchone()
    if prior is None or prior[0] != payload:
        raise ConflictingEvent("event ID already has a different payload")
    return False


if __name__ == "__main__":
    from contextlib import closing

    with closing(sqlite3.connect(":memory:")) as conn:
        ensure_schema(conn)
        with conn:
            print(f"first insert: {record_event(conn, 'evt-7', b'abc')}")
            print(f"same payload: {record_event(conn, 'evt-7', b'abc')}")
