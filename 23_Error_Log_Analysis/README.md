# 23 · Streaming log analysis

![Read bounded records, reject malformed lines, then count known service outcomes](lab/flow.svg)

A single broken record should not block troubleshooting. The analyzer counts known events without retaining previous lines and drains an oversized line before continuing. The TSV input matches [chapter 22](../22_Error_Log_Generation/).

## Run from this chapter

```sh
make -C lab demo test examples
```

Expected demo: `ok=1 timeout=1 failed=0 rejected=1`. After building, `./lab/build/demo /path/to/your-synthetic.tsv` reads a local file. Try `make -C lab run-05_error_ratio` ahead of connecting a real alert.

| Entry | Example | Why it matters |
|---|---|---|
| 01 | [Summarize a bounded log stream](lab/demo.c) | Process terminal partial lines and recover after a malformed record |
| 02 | [Raise a threshold event](lab/examples/02_alert_threshold.c) | Convert counts into an explicit alert rule |
| 03 | [Gate on data quality](lab/examples/03_data_quality_gate.c) | Distinguish missing valid data from healthy service |
| 04 | [Measure interval deltas](lab/examples/04_interval_delta.c) | Notice counter resets instead of silently underflowing |
| 05 | [Calculate an error fraction](lab/examples/05_error_ratio.c) | Check the denominator and preserve a separate rejected-data metric |

Copy `lab/block.h` and `lab/block.c`; give `log_summarize` a blocking binary stream. It returns `0` and fills the output counts, or returns an errno-style error and leaves the output untouched. Each record is bounded at 95 bytes before newline. A record with embedded NUL is rejected.

**Limits:** The base analyzer checks timestamp shape, not calendar semantics or online time windows. Add file size limits if users can provide arbitrary streams, and monitor malformed lines independently so a large rejected fraction does not hide outage signals.

**Try it:** Generate two invalid lines followed by a correct line. Verify alert quality is judged separately from service success rate.
