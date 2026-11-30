# 01 · Checked configuration in C

![Inputs pass through range checks before the code converts units and commits a typed configuration.](lab/flow.svg)

A board service may load a polling period and batch size from a config file.
This lab shows how to turn input numbers into a small, typed runtime contract
using a struct, named limits, conditionals, and a checked unit conversion.

From this chapter, run `make -C lab demo test examples` with a C11 compiler and Make.
Expected demo: **period_us=250000, batch_size=8, enabled=yes**.

## Five industry patterns to run

Run the primary demo with `make -C lab demo` and all four additional
examples with `make -C lab examples`. Each checks its expected result.

1. **[Checked configuration](lab/demo.c)**: Validate types and ranges before storing the live polling configuration.
2. **[Checked unsigned addition](lab/examples/02_checked_add.c)**: Reject overflow before adding counters; preserve the result on failure.
3. **[Enum state transitions](lab/examples/03_enum_state.c)**: Keep permitted events explicit and require acknowledgement after a fault.
4. **[Signed ADC conversion](lab/examples/04_signed_sensor_units.c)**: Decode a 12-bit signed sample without an implementation-defined cast.
5. **[Bounded channel index](lab/examples/05_bounded_index.c)**: Check an index before looking up an ADC channel.

## Copy into a project

Copy [block.h](lab/block.h) and [block.c](lab/block.c), include the header,
and compile the source alongside your caller. Rename both files together if
your project already uses these generic names. Call
`cb_poll_config_init(&config, period_ms, batch_size, enabled)` after parsing
the raw values. Period is 10–60,000 ms, batch size is 1–256, and enabled must
be exactly 0 or 1.

The function checks before narrowing or multiplying. On false, the output
is unchanged; choose a safe startup state rather than enabling polling with
guessed values. Tests exercise both ends of the range, an oversized input,
a bad enabled value, and unchanged output on failure.

**Limit:** It doesn't parse a file, authenticate settings, or guarantee your
board can service the chosen period. Update the bounds for the real scheduler.

**Try it:** Add a jitter setting. Validate that it is nonnegative and no
larger than the requested period before storing it.

[Runnable demo](lab/demo.c) · [Tests](lab/test_block.c)
