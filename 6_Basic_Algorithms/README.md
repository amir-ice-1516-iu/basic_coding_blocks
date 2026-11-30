# 06 · Merge overlapping outage intervals

![Validate fault intervals, sort by start, merge overlaps and adjacencies, and then sum the nonoverlapping duration.](lab/flow.svg)

Two sensors can report overlapping faults for the same machine. Simply
summing durations overcounts downtime. Sort by start and then build the
union so each tick is counted once.

From this chapter, run `make -C lab demo test examples`. The demo prints **[10, 35)**,
**[40, 42)**, and **Downtime: 27 ticks**.

## Five industry patterns to run

Run the primary demo with `make -C lab demo` and all four additional
examples with `make -C lab examples`. Each checks its expected result.

1. **[Interval union](lab/demo.c)**: Merge overlapping fault durations before totaling.
2. **[Binary lower bound](lab/examples/02_lower_bound.c)**: Find the first matching or larger calibration breakpoint in a sorted array.
3. **[Stable insertion sort](lab/examples/03_stable_small_sort.c)**: Keep the arrival order of equal-priority records in short batches.
4. **[Moving average](lab/examples/04_moving_average.c)**: Smooth a fixed window with a widened accumulator.
5. **[Elapsed time through rollover](lab/examples/05_elapsed_wrap.c)**: Use unsigned subtraction for an elapsed-time check across one counter wrap.

## Copy into a project

Copy [block.h](lab/block.h) and [block.c](lab/block.c). Provide a mutable
array of `cb_interval` values and its element count. Intervals are half-open
`[start, end)` using one unsigned 64-bit clock and one unit. On success,
`cb_intervals_merge(items, &count, &total)` overwrites the leading
`count` entries with the merged intervals and returns the union length
through `total`. Empty ranges are dropped and adjacent ranges join.
Reversed ranges return false without modifying the array or outputs.
Copy the input first if other code needs original order or content.

**Limit:** The merge sweep is O(n), plus the C library's `qsort` time and
scratch space. Bound the input size and choose a target-specific sort for
strict timing or stack constraints. Do not combine multiple machines or
clock domains, tick counter rollover, or missing telemetry without an
explicit policy.

**Try it:** Clip ranges to a reporting period before merging. Test a range
ending exactly at the window start and one spanning the full window.

[Runnable demo](lab/demo.c) · [Tests](lab/test_block.c)
