# 18 · Software architecture: separate policy from clock and storage

![A use case validates a sensor sample, classifies it, reads its ingestion time, and saves the event](lab/flow.svg)

The policy says whether a reading triggers a warning; it does not fetch the time or open a database itself. A **port** is a function contract for a dependency. An **adapter** implements that contract for a real clock or storage service. In tests a fake clock and in-memory store make failures and timestamps repeatable.

```sh
make -C lab demo test
```

From this folder, expect `sensor=7 warning time=1700000000`. No network, hardware or database is required.

## Copy and adapt

Copy `lab/block.h` and `lab/block.c`. Wire the clock and store function pointers at the application entry point. Sensor ID zero and missing adapters return `INGEST_INVALID` without I/O. The threshold is inclusive and in the same fixed-point units as the reading. The clock supplies Unix ingestion seconds; this is not the sensor’s sampling time. If either adapter returns nonzero, the status identifies that adapter and preserves its code. The output observation is written only after successful storage. A storing adapter must copy the observation if retaining it, never keep a borrowed pointer to the stack event.

The generic service has no atomic storage, durability, retries or deduplication. Design these properties in the adapter; an ambiguous store failure can mean the event already landed. Call once per stable event ID where the application needs idempotence. This demo is not an interlock.

**Try it:** make the fake clock fail and check that the store is not called; then swap in another clock without changing the policy.

## Five runnable examples

Run them all from this folder with `make -C lab demo examples test`. The short demonstrations use assertions to check known outcomes; they are not drop-in service loops. Keep assertions enabled when running them. When adapting a demonstration, handle runtime errors explicitly.

| # | Entry | Industry pattern |
|---|---|---|
| 1 | [Clock and storage ports](lab/demo.c) | Test a business use case with in-memory adapters and a deterministic timestamp. |
| 2 | [Pure state machine](lab/examples/02_pure_state_machine.c) | Move policy into an input/state transition that is testable without actuators. |
| 3 | [Immutable runtime settings](lab/examples/03_immutable_config.c) | Check related settings together before handing a const view to worker code. |
| 4 | [Outbox identity](lab/examples/04_outbox_identity.c) | Detect identical retries and conflicting duplicates; a real durable outbox needs a storage transaction. |
| 5 | [Adapter error boundary](lab/examples/05_adapter_error_boundary.c) | Translate error categories at the boundary rather than exposing raw adapter details. |
