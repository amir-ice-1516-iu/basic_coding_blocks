# 06 · Merge fault intervals before measuring downtime

![Fault windows are validated, ordered by timestamp, merged, and totaled without double counting](lab/flow.svg)

Flow: Check time ranges | Sort by start | Merge overlapping | Sum union duration

An industrial dashboard may receive alarms from multiple sensors for one
machine outage. Summing alarm durations double counts overlaps. Sort once and
merge the ranges before calculating the covered duration.

**Run from this folder** (Python 3.10+, standard library):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo: `Merged intervals: [(10, 35), (40, 42)]` and
`Downtime: 27 ticks`.

## Copy and adapt

Copy [block.py](lab/block.py). `merge_intervals(iterable)` returns a new
list of ordered, nonoverlapping intervals. `downtime(iterable)` returns
their total length. Intervals are half-open: `[start, end)`. Zero-length
intervals are ignored, adjacent intervals join, and negative, reversed,
or noninteger boundaries raise `ValueError`.

Time is O(n log n) from sorting, and additional memory is O(n). Establish
one clock and one unit before merging. Clip events to the relevant reporting
period; never compute plant availability from mixed machine IDs, an
unbounded feed, or missing data without an explicit policy.

**Try it:** Clip ranges to `[15, 40)` before merging. Test an interval
ending exactly at 15, an interval crossing both bounds, and two overlaps.

[See the tests](lab/test_block.py).
