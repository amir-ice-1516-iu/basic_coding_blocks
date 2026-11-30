# PyQt5 telemetry table with a C snapshot core

Give a telemetry table one set of native rules for display status and ownership. [PyQt5 binds Qt5 to Python](https://www.riverbankcomputing.com/software/pyqt/intro); the runnable examples here are C cores for an adapter, not a C implementation of PyQt5.

![PyQt5 telemetry table with a C snapshot core flow](lab/flow.svg)

## Try it

From this folder on Linux or WSL:

```sh
make -C lab demo test examples
```

| Entry | Learn by running |
| --- | --- |
| 1. [demo.c](lab/demo.c) | Classify a row by temperature with independent invalid and bounds errors. |
| 2. [02_format_temperature.c](lab/examples/02_format_temperature.c) | Format milli-Celsius into bounded display storage without losing numeric sort order. |
| 3. [03_model_changed.c](lab/examples/03_model_changed.c) | Find the inclusive dirty-row interval for `dataChanged` when row count is unchanged. |
| 4. [04_stale_role.c](lab/examples/04_stale_role.c) | Expose data freshness separately from measurement severity. |
| 5. [05_owned_snapshot.c](lab/examples/05_owned_snapshot.c) | Copy a bounded snapshot before a producer reuses its buffer. |

## Reuse it

Copy `lab/block.h` and `lab/block.c` together. Example-specific functions are small enough to extract, but review their assumptions and bring along the matching tests.

Run `make -C lab shared` for the Linux shared library. Bind `telemetry_status_at(const int32_t *, size_t, size_t)` as C `int` returning a status; preserve the input array through the call. Copy while the producer guarantees a stable source, then hand off on the GUI thread. Use the model’s proper insert/remove/reset protocol instead of `dataChanged` if the shape changes. The test does not instantiate Qt.

**Exercise:** Add a severity band or hysteresis to avoid visual flicker near 85 °C. Write the transition tests first.
