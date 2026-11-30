# 02 · Keep machine output separate from diagnostics

![One bounded input line is validated and sent either to data output or to diagnostic output](lab/flow.svg)

Flow: Read bounded line | Validate UTF-8 JSON | Write data or error | Continue stream

A daemon or shell pipeline should be able to parse your output even when
an input record is bad. This lab shows how to keep machine-readable output
separate from human diagnostics, with bounded reads instead of loading an
entire telemetry capture into memory.

**Run from this folder** (Python 3.10+, standard library):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo: data records `{"temp_mc":21500}` and `{"temp_mc":21750}`;
diagnostic `line 2: invalid reading`; one record rejected.

## Copy and adapt

Copy [block.py](lab/block.py) and call
`filter_readings(source, output, errors, max_line_bytes=256)`. Outside
the simulated demo, pass `sys.stdin.buffer`, `sys.stdout`, and `sys.stderr`.
Each line is a UTF-8 JSON object with an integer `temp_mc` in millidegrees
Celsius. Extra fields are discarded. Duplicate keys, out-of-range data,
nonstandard JSON constants, and malformed records are rejected without
echoing the source. An oversized record is drained to newline, and filtering
then resumes. The function returns the number of rejected records.

The limit includes the final linefeed when present. An invalid limit raises
`ValueError`; I/O errors propagate, so the calling program can choose its
own failure status. This tool expects a buffered blocking stream, not a
nonblocking UART reader. For untrusted live input, also impose time and total
input budgets, and rate-limit diagnostics.

**Try it:** Feed an oversized line between two valid records and check that
both valid records make it to output. Then add a bounded integer
`sensor_id` field and write a test for a missing ID.

[See the tests](lab/test_block.py).
