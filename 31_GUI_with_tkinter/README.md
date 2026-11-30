# Tkinter settings validation with a C core

Keep the device setting rules reusable between a Tkinter control panel and firmware tools. [Tkinter is Python’s interface to Tcl/Tk](https://docs.python.org/3/library/tkinter.html); the examples below are the native C logic a Tkinter callback can call, not Tkinter widgets written in C.

![Tkinter settings validation with a C core flow](lab/flow.svg)

## Try it

From this folder on Linux or WSL:

```sh
make -C lab demo test examples
```

| Entry | Learn by running |
| --- | --- |
| 1. [demo.c](lab/demo.c) | Parse an interval and reject non-decimal input or values outside 1–3600 seconds. |
| 2. [02_commit_form.c](lab/examples/02_commit_form.c) | Validate a draft before updating the committed configuration. |
| 3. [03_debounce_edits.c](lab/examples/03_debounce_edits.c) | Coalesce rapid text edits and test tick wraparound. |
| 4. [04_worker_generation.c](lab/examples/04_worker_generation.c) | Ignore stale results and any completion received after window close. |
| 5. [05_ui_error_message.c](lab/examples/05_ui_error_message.c) | Convert native error codes into useful messages. |

## Reuse it

Copy `lab/block.h` and `lab/block.c` together. Example-specific functions are small enough to extract, but review their assumptions and bring along the matching tests.

Run `make -C lab shared` for the Linux shared library. Its C entry point is `int interval_seconds(const char *)`; pass ASCII bytes with no embedded NUL and bind the exact argument and return types in your adapter. Collect worker results with a thread-safe queue and drain it on the Tk thread via `after()`. Do not call widgets from these C examples. Use a real persistence adapter before claiming a value was durably saved.

**Exercise:** Add a boundary case for a Unicode numeral in your GUI adapter. Decide whether it is rejected or deliberately normalized before calling C.
