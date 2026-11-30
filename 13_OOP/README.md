# 13 · OOP: compose a reporter with a sink

![A sensor reading passes through validation, becomes an event, and goes to a replaceable sink](lab/flow.svg)

Flow: Read sensor | Validate range | Create event | Publish to sink

An object can own one clear responsibility. Here, `ReadingReporter` owns input validation and delegates transport to an `EventSink`. A frozen dataclass describes the observation without mixing in I/O. The protocol says what an adapter must do without requiring it to inherit a particular base class.

**Use this for:** validation before pushing telemetry to a queue, logger, or test recorder. Composition keeps your validation tests independent of the hardware. Do not introduce classes merely to wrap unrelated functions.

## Run it

From this folder with Python 3.10+:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The demo prints `pump-1: 42`. No packages, hardware or network are needed.

## Copy and adapt

Copy `lab/block.py` and its tests. Construct `ReadingReporter(sink, minimum, maximum)` with inclusive integer bounds. Call `report(sensor, reading)` for an integer reading with a nonblank name; surrounding whitespace is stripped. Invalid bounds or readings raise `ValueError` without publishing. A sink error propagates to the caller. No retries, persistence, or thread safety are implied; replace `MemorySink` with a deliberate adapter and decide how the caller handles failures. If publishing can partially succeed, establish an idempotency contract before retrying.

**Try it:** add a second sink that formats an event for the console. Verify the reporter does not have to change. Confirm the repository licence and adapter's production behaviour before deployment.
