# 20 · SQL and RDBMS: idempotent SQLite inserts

![A stable event ID and bound payload reach one transaction; identical retries are accepted without a second row, and conflicts are rejected.](lab/flow.svg)

Flow: Validate event | Bind SQL parameters | Insert or compare | Commit or roll back

![Animated walkthrough of SQLite insert and deduplication](lab/walkthrough.gif)

**What you learn.** A transaction groups writes; idempotency means repeating the same request does not duplicate its effect. Local telemetry stores and background workers often receive the same event twice after a restart or lost acknowledgment. Give each event a stable ID, constrain it to one row, and treat reusing that ID with different bytes as a conflict.

## Run from this folder

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The demo prints `first insert: True` and `same payload: False`. The tests also close and reopen a temporary database, verify that SQL punctuation is treated as literal data, and check that a conflict can roll back a batch.

## Copy into a project

Copy `lab/block.py` after reviewing the repository licence. Open a SQLite connection, call `ensure_schema(conn)`, and write inside a caller-owned transaction such as `with conn:` on a standard connection with transaction handling enabled. `record_event(conn, event_id, payload)` returns true for a new row, false for an exact retry, and raises `ConflictingEvent` for different bytes under an existing ID. Handle SQLite errors at the application boundary and close the connection explicitly; a connection transaction context does not close it.

**Limits.** Use SQLite 3.24 or later for the conflict clause. This starter table is not a complete telemetry outbox: add migration/version control, retention, retry policy and acknowledgment state if required. Commit before acknowledging an event externally. Persist IDs with the events so retries reuse them. Configure lock timeouts and storage behavior for the real workload.

**Try it.** Add a bounded query for the first N pending events after designing an explicit pending/acknowledged state. Keep the reset/reopen tests.
