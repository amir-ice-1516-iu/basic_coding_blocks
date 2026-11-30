# 08 · Debugging: keep the events before a fault

![Capture time-ordered breadcrumbs using a bounded history](lab/flow.svg)

A flight recorder is a small fixed-storage history of event codes. Keep a trace of a failure sequence without printing each event or allocating memory on the hot path.

## Run it (Linux or WSL, C11 compiler and Make)

```sh
make -C lab demo test
```

The two-slot demo prints `#1 tick=107 event=1`, `#2 tick=109 event=2`, and `overwritten=1`. The earlier startup breadcrumb was replaced on purpose.

## Copy and adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c). Call `cb_trace_init()` with a caller-owned buffer and pass monotonically increasing ticks to `cb_trace_push()`. Equal ticks are allowed; sequence numbers break ties. Read snapshots oldest first with `cb_trace_at()`. Invalid event codes, tick regressions, an unusable trace, and eventual sequence exhaustion return `false`. The overwrite counter tells you how much history is missing.

**Integration limits:** One owner or external synchronization only. A 32-bit hardware tick must be extended across rollover before use; do not pass its raw wrapped value here. Tick units and event-code meanings belong in the product documentation. This is neither persistent nor crash-proof; never include keys, packets or customer data in an event code translation.

**Try it:** Run a one-slot replay and use an assertion to show that only the most recent event remains.

## Five C entries

Run the four extra entries with `make -C lab examples`. Each executable performs
its own checks and returns nonzero on a failed check.

| Entry | Industry use and guardrail |
| --- | --- |
| 01 · [Fault breadcrumbs](lab/demo.c) | Use the event ring to capture chronology and diagnose an overwritten trace. |
| 02 · [Typed failure context](lab/examples/02_error_context.c) | Return both the error code and its stage; omit raw data in logs. |
| 03 · [Rising/falling masks](lab/examples/03_change_trace.c) | Compare prior and current snapshots; emit only relevant transitions to reduce noise. |
| 04 · [Bounded hex display](lab/examples/04_bounded_dump.c) | Format at most eight bytes from a synthetic fixture. Never apply it to secret or customer data. |
| 05 · [Saturating counter](lab/examples/05_saturating_counter.c) | Retain a visible maximum fault count rather than silently returning to zero after overflow. |
