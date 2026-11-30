# 20 · SQL: safe SQLite event storage

![The SQLite write binds values, checks for exact retries, and returns the transaction choice to the caller](lab/flow.svg)

A restart or lost acknowledgment can deliver the same event twice. A stable ID and a unique key let the database enforce the rule instead of relying on a race-prone “check, then insert” flow.

## Run from this chapter

On Debian or Ubuntu, install the SQLite development package (`libsqlite3-dev`) if it is missing. SQLite 3.24 or newer is needed for the UPSERT clause.

```sh
make -C lab demo test examples
```

Expected demo: `first insert: inserted; retry: already present`. Use `make -C lab run-03_savepoint` for one extra.

| Entry | Example | Why it matters |
|---|---|---|
| 01 | [Insert by stable event ID](lab/demo.c) | Retry identical data without duplicating a row; reject changed bytes under the same ID |
| 02 | [Page using a key cursor](lab/examples/02_list_page.c) | Traverse in deterministic order with a bound limit and no offset scan |
| 03 | [Rollback to a savepoint](lab/examples/03_savepoint.c) | Discard part of a transaction without losing earlier work |
| 04 | [Advance a schema version](lab/examples/04_schema_version.c) | Keep a simple migration and its version update in one transaction |
| 05 | [Set a bounded busy policy](lab/examples/05_busy_policy.c) | Treat contention as a condition to handle, not a reason to block forever |

Copy `lab/block.h` and `lab/block.c` and link `-lsqlite3`. Call `store_init` once on a writable connection. Start `BEGIN IMMEDIATE`, call `store_put`, then commit or roll back. On `SQLITE_OK`, inspect the result: inserted, identical replay or conflicting data. On SQLite errors the output is unchanged. Reject on conflict by rolling back according to the caller's policy. Always bind values and finalize prepared statements.

**Limits:** Do not acknowledge a device event before commit succeeds. This is not a complete outbox, a migration manager, or a power-loss certification. Decide on lock retries, lifecycle, retention, indexes, storage sync and concurrency tests before deployment. Use a new database created with this schema, not a legacy database merely because it has a table named `events`.

**Try it:** Add a two-event batch where the second conflicts, and confirm the first event is absent after rollback.
