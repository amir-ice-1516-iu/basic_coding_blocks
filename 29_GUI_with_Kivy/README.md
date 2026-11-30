# 29. GUI with Kivy: native C status logic behind a GUI

![A reading and the last state enter a C function; the resulting status goes back to a GUI.](lab/flow.svg)

**When to use it:** A touch-panel application needs to display equipment
status consistently, but its native C logic needs to be tested without
a screen. The chapter is a **C11 lab**. Kivy is a Python UI framework;
this example supplies a reusable C core and a C ABI, not a Kivy GUI
rewritten in C.

## Build and try

From this chapter, run:

```sh
make -C lab demo test
```

The demo reports `72 C -> normal`, then alarms at 81 C, remains in alarm
at 77 C, and clears at 74 C. Tests cover exact threshold boundaries, a
lost sample, implausible readings, and invalid configuration.

## Five runnable C examples

Run every example with `make -C lab examples`.

| # | Source | Reuse pattern |
|---|---|---|
| 01 | [Alarm state model](lab/demo.c) | Keep status stable with independent trip and clear thresholds |
| 02 | [Telemetry freshness](lab/examples/02_freshness.c) | Mark a reading stale using a monotonic counter |
| 03 | [Display label](lab/examples/03_label_format.c) | Format a status string into a bounded caller buffer |
| 04 | [Chart scaling](lab/examples/04_chart_scaling.c) | Clip outliers and map a data value to screen coordinates |
| 05 | [Button edge event](lab/examples/05_event_edges.c) | Submit one logical action per press, not per sample |

All five examples are native C and run headless. The ABI can be bound to Kivy
without putting presentation logic inside a widget callback.

## Copy / adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c), or on Linux build a
loadable module with `make -C lab shared`. `alarm_step` takes the previous
alarm flag, sample-valid flag, temperature and thresholds in millidegrees
Celsius, and an output pointer for the next alarm flag. Use `0` or `1` for
each flag. An alarm turns on at or above the trip threshold and stays on until
the value falls below the clear threshold. This gap, called hysteresis,
prevents rapid toggling. A missing or invalid sample keeps the prior state;
bad configuration returns `PRESENTER_BAD_CONFIG` without writing the output.
Check the return code and show stale/invalid readings explicitly.

For a Kivy front end, bind the C symbol using your FFI (e.g. `ctypes`
maps these arguments to C int, C int, int32, int32, int32, and pointer to
C int). Map status codes to a visible state and store the new alarm flag
in your presenter. Use the GUI thread for widget updates and keep hardware
I/O out of it. The C demo and a Linux shared-library ABI call were tested;
a Kivy GUI, OS portability of the shared object, and physical input were not.
This model does not operate equipment or replace a safety interlock.

**Try it:** Move the clear threshold to 70 C. Add a test explaining why
74 C no longer clears the alarm.
