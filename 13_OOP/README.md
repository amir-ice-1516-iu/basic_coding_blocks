# 13 · OOP in C: compose a reporter with a sink

![A sensor reading is validated and handed to an injected sink](lab/flow.svg)

A struct holds state and function pointers supply behavior. Here the reporter owns the validation policy. The sink decides where valid readings go. The same reporter can use a serial adapter in a product, a console in a demo, or a spy callback in a test.

```sh
make -C lab demo test
```

From this folder, expect `sensor 7: 42`; the asserts are silent on success. No hardware is needed.

## Copy and adapt

Copy `lab/block.h` and `lab/block.c` (or rename them together to avoid generic filenames). Call `reporter_init` with a nonnull sink and inclusive integer limits. Sensor ID zero is invalid. Limits are in the application’s chosen scaled units; no unit conversions happen here. `reporter_report` returns a typed status and preserves the sink’s error number. Invalid samples do not call the sink. The call is synchronous, the context is borrowed, and the reporter provides no locking or retries. Keep the context alive and protect shared adapters; if publishing might partially succeed, define idempotency before retrying.

**Try it:** substitute a callback that counts samples and confirm validation does not change.

## Five runnable examples

Run them all from this folder with `make -C lab demo examples test`. The short demonstrations use assertions to check known outcomes; they are not drop-in service loops. Keep assertions enabled when running them. When adapting a demonstration, handle runtime errors explicitly.

| # | Entry | Industry pattern |
|---|---|---|
| 1 | [Reporter + pluggable sink](lab/demo.c) | Rejects out-of-range input before the sink; preserves downstream error codes. |
| 2 | [Device vtable](lab/examples/02_device_vtable.c) | Swap a device adapter behind a small read interface; missing context returns ENODEV. |
| 3 | [Sink decorator](lab/examples/03_sink_decorator.c) | Count successes and failures while passing results through unchanged; counters need external synchronization. |
| 4 | [Opaque session](lab/examples/04_opaque_session.c) | Expose transitions through a forward-declared handle; the single-file lab shows where the public/private split belongs. |
| 5 | [Tagged event](lab/examples/05_tagged_event.c) | Represent bounded variants in a tagged union; check formatted output for truncation. |
