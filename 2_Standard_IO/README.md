# 02 · Separate telemetry from diagnostics

![Read one bounded record, validate it, then route values to stdout and diagnostics to stderr.](lab/flow.svg)

![Animation of bounded input and separate output streams](lab/walkthrough.gif)

Shell pipelines need stable machine output even when a sensor log contains bad
lines. This example normalizes newline-delimited temperature readings and
keeps diagnostics off the data stream. It never echoes rejected source bytes.

From this chapter, run `make -C lab demo test examples`. The demo's stdout contains
**21500** and **-400**. Its stderr contains **invalid reading**. To try an
actual pipeline:

```sh
printf '21500\ninvalid\n-400\n' | lab/build/demo --stdin >readings.txt 2>errors.txt
```

Exit status is 0 for an all-valid stream, 1 for rejected records, and 2 for
an I/O failure at the command boundary.

## Five industry patterns to run

Run the primary demo with `make -C lab demo` and all four additional
examples with `make -C lab examples`. Each checks its expected result.

1. **[Separate data and diagnostics](lab/demo.c)**: Filter bounded sensor readings without putting the error text on stdout.
2. **[Exact binary frame](lab/examples/02_exact_binary_frame.c)**: Distinguish a full little-endian word, short frame, and clean EOF.
3. **[Escape control bytes](lab/examples/03_escape_control_bytes.c)**: Represent control characters as printable data so they cannot forge terminals or log lines.
4. **[Write all with EINTR recovery](lab/examples/04_write_all.c)**: Use a fake sink to exercise partial progress, interruption, and a zero-write failure.
5. **[Flush a prompt before reading](lab/examples/05_flush_command_prompt.c)**: Ensure a redirected or buffered prompt appears before waiting for operator input.

## Copy into a project

Copy [block.h](lab/block.h) and [block.c](lab/block.c) and call
`cb_filter_readings(input, output, errors)` with distinct, blocking
`FILE *` streams. The helper returns -1 for I/O or argument failure, leaves
streams owned by the caller, and flushes both outputs before reporting
success. A record is an ASCII signed decimal integer in millidegrees
Celsius, in range -55,000 to 150,000, without spaces. A leading minus is
allowed; a leading plus is not. LF is the record separator, CRLF is
accepted, and the final record can omit LF. The 48-byte limit excludes LF.
An oversized record is drained through its boundary without growing RAM.

**Limit:** A blocking source can stall indefinitely; add an outer timeout
and rate limits for untrusted streams. stdout may already contain earlier
accepted data if a later I/O error occurs. This is not an atomic output batch.

**Try it:** Send a long invalid line between two valid readings. Check that
the second valid line arrives on stdout without joining the diagnostic.

[Runnable demo](lab/demo.c) · [Tests](lab/test_block.c)
