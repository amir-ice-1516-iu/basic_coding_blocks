# 22 · Structured log generation

![A fixed code selects severity and an allowlist filters fields before the writer emits a TSV event](lab/flow.svg)

Write predictable fields instead of arbitrary prose. Operators can then group failures by a short event code without needing credentials, raw sensor frames or personal details.

## Run from this chapter

```sh
make -C lab demo test examples
```

The demo prints a UTC timestamp, `WARN`, `sample_timeout`, a non-secret source ID, and attempt `2`, separated by tabs. Run one extra with `make -C lab run-03_rate_limit`.

| Entry | Example | Why it matters |
|---|---|---|
| 01 | [Emit an allowlisted event](lab/demo.c) | Prohibit line injection and standardize event severity |
| 02 | [Filter by severity at the sink](lab/examples/02_severity_filter.c) | Keep hot-path successes out of a warning-only output |
| 03 | [Rate-limit repeated output](lab/examples/03_rate_limit.c) | Preserve useful counts without flooding storage |
| 04 | [Rotate and reopen an output file](lab/examples/04_log_rotation.c) | Send new records to the correct file after rotation |
| 05 | [Handle a failed log sink](lab/examples/05_sink_failure.c) | On Linux, use `/dev/full` to see a write fail without filling the disk |

Copy `lab/block.h` and `lab/block.c`. Pass `log_write` a file stream, event enum, allowlisted source ID, attempt count and UTC timestamp. Return is `0` or an errno-style positive error. The caller owns flush, closing, log retention and what happens if writes fail. Give log producers only identifiers approved for logs; syntactic validation cannot recognize secrets hidden in legitimate-looking IDs.

**Limits:** An accepted buffered event is not yet on disk. Check flush/close for a final write error, and coordinate rotation with all writer processes. Use a local non-secret synthetic file to experiment.

**Try it:** Pipe the output of `lab/build/demo` into a temporary file and read it with [chapter 23](../23_Error_Log_Analysis/).
