# 12 · Coding practice: separate decisions from I/O

![Evaluate validated sensor data before calling an injected I/O adapter](lab/flow.svg)

Build a pure, deterministic decision function and put side effects at the edge. You can then test exact boundaries with synthetic samples without a sensor, clock, network or test double for every dependency.

## Run it (Linux or WSL, C11 compiler and Make)

```sh
make -C lab demo test
```

Expected lines: `no-action`, `alert`, `review`. The last hot measurement is stale, so it asks for review instead of claiming a current temperature alarm.

## Copy and adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c). Use `cb_evaluate(reading, policy)` for a pure decision. Temperatures are integer milli-Celsius and age is milliseconds. A stale reading takes priority over temperature. Invalid limits or readings return `CB_BAD_INPUT`. `cb_evaluate_and_emit()` calls a supplied callback once for an actionable result; a failed callback is reported explicitly, and the product decides whether to retry. The test injects a recording callback instead of sending anything.

**Integration limits:** Compute age from a monotonic clock. This block has no hysteresis, delivery durability, repeat suppression, or process safety guarantees. Retry or duplicate handling belongs in the application layer; do not use a demo as an independent safety control.

**Try it:** Add a low-battery review rule and a test for what happens when battery and temperature are both out of range.

## Five C entries

Run the four extra entries with `make -C lab examples`. Each executable performs
its own checks and returns nonzero on a failed check.

| Entry | Industry use and guardrail |
| --- | --- |
| 01 · [Pure decisions and injected output](lab/demo.c) | Test sensor policy with deterministic examples before connecting a real adapter. |
| 02 · [Compile-time contract](lab/examples/02_compile_time_contract.c) | Make wire-layout assumptions fail at build time rather than silently changing a protocol. |
| 03 · [Explicit state machine](lab/examples/03_state_transition.c) | Use a closed transition table so unrecognized actions do not mutate state. |
| 04 · [Explicit resource ownership](lab/examples/04_resource_owner.c) | Make cleanup safe to call repeatedly by clearing ownership before the release callback. |
| 05 · [Versioned payload](lab/examples/05_versioned_payload.c) | Check the protocol version and bounds before assigning a parsed structure. |
