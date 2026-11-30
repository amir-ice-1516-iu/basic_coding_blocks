# 23 · Log analysis: count events without loading a file

![The analyzer streams bounded records, validates event shape, counts known codes and reports rejected lines.](lab/flow.svg)

Flow: Read bounded line | Skip invalid records | Count known codes | Return summary

**What you learn.** A log summary should operate on one record at a time. This starter analyzer counts a fixed vocabulary of structured JSON events and reports rejected records without failing the entire run. Use it on a saved log, such as output from [lesson 22](../22_Error_Log_Generation/), to get an incident overview.

## Run from this folder

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo: `{"counts": {"sample_ok": 1, "sample_timeout": 1}, "invalid": 1}`.

## Copy into a project

Copy `lab/block.py` after reviewing the repository licence. Open a saved local file in binary mode and pass the stream to `summarize(source, max_line_bytes=4096)`. The returned `Summary` contains per-event counts and the rejected-record count. An overlong record is drained in fixed-size chunks and contributes one rejection. Bad byte limits raise `ValueError`; failures reading the stream propagate.

**Limits.** The line length includes the newline, if present. Timestamp and source must be strings, but this demo is not a full semantic validator and does not parse time windows. It assumes a normal blocking binary file and scans it to EOF; add whole-file size or elapsed-time caps if operators provide untrusted inputs.

**Try it.** Write a test with a record exactly at the byte limit, followed by one just over it and a valid final record. Confirm only the oversized record is rejected.
