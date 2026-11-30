# 09 · Time complexity: find a telemetry time window

![Block diagram for preprocessing samples and finding an interval with binary search](lab/flow.svg)

Flow: Sort samples once | Index timestamps | Bisect both bounds | Yield matching rows

If a tool queries a frozen telemetry snapshot repeatedly, scanning every row on every request does more work than needed. Sort once, use two binary searches to find the matching indexes, and yield just those entries.

## Run it

From this folder (Python 3.10+):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected: `Window [150, 300):` and then `200 ms: 19.6`. The sample at 300 is not returned because the stop boundary is exclusive.

## Copy and adapt

Copy [lab/block.py](lab/block.py). Pass one device's immutable records into `SampleIndex(iterable)`, then iterate `index.range(start_ms, stop_ms)`. Times are nonnegative integer milliseconds in one consistent epoch. Nonfinite values, duplicate timestamps within that device, and reversed windows raise `ValueError`. Empty windows are valid. To handle higher-resolution timestamps, change the units consistently; if events can share a time, use a composite key or grouped values instead of silently dropping records.

| Strategy | Preparation | One window with k matches |
| --- | --- | --- |
| Scan existing rows | None | O(n) |
| Sort + binary search | O(n log n) | O(log n + k) |

**Limits:** The snapshot uses O(n) memory and is not built incrementally. A one-off scan is often better; a long-running ingest service may need an indexed database or periodically replaced snapshot. This lab asserts correctness, not target runtime.

**Try it:** Change the interval to include the final sample, then use the naive-scan test to confirm your boundary rule across several windows.
