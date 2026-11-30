# 18 · Software architecture: separate policy from I/O using ports

![A telemetry use case validates, classifies, timestamps and saves a reading through injected adapters](lab/flow.svg)

Flow: Validate reading | Classify threshold | Get UTC timestamp | Save through port

A **port** is an interface the use case needs. An **adapter** implements it for a concrete system. The ingestion service classifies an observation and depends on repository and clock ports. The demo provides an in-memory adapter and fixed clock, so the policy is testable without a broker, database, or wall clock.

**Use this for:** an edge gateway application that should preserve business rules as its input transport or storage changes. Keep the composition at an entry point; do not let the domain import hardware drivers.

## Run it

From this folder with Python 3.10+:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The demo prints `pump-1: warning at 2026-01-01T00:00:00+00:00`.

## Copy and adapt

Copy `lab/block.py` and the tests. Inject any repository with `save(Observation)` and a callable returning a timezone-aware `datetime` into `Ingest(repo, clock, warning_at=80)`. `record(sensor, value)` normalizes the sensor name and UTC time, classifies at or above the inclusive threshold as `warning`, and returns a frozen observation **only** after save completes. Malformed input or clock data raises `ValueError`; repository errors propagate. The in-memory adapter is single-process, not durable, and does not provide audit, deduplication, transactions or thread safety. Time shown by this example is ingestion time, not sensor measurement time.

For deployment give persisted observations stable IDs, define duplicate and retry semantics, and use a durable transaction/outbox where delivery guarantees matter. Do not use this demo as an operational alarm or interlock.

**Try it:** implement a repository that only counts saves, then test that invalid input never calls it.
