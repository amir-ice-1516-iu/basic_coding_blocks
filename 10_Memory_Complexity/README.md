# 10 · Memory complexity: keep a bounded rolling average

![Block diagram for rolling statistics over a bounded stream](lab/flow.svg)

Flow: Read one sample | Evict oldest value | Update running sum | Emit one summary

Continuous sensor input cannot safely accumulate forever. Keep only the newest N readings in a double-ended queue. Subtract the reading that leaves, add the reading that enters, and divide the exact sum by the current count.

## Run it

From this folder (Python 3.10+):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected: the window fills from `n=1 mean=1000.0` to `n=3 mean=1100.0`; the last line is `n=3 mean=1133.3`.

## Copy and adapt

Copy [lab/block.py](lab/block.py). Pass an iterator of signed 32-bit integers and a positive `width` to `rolling_summary(samples, width)`. Consume values one at a time. The first N–1 summaries are warm-up; callers should decide whether to act on them. Inputs can be fixed-point readings such as milli-degrees. Invalid width or sample raises `ValueError` **during iteration**, not at iterator construction. The sample source's exceptions propagate.

**Limits:** It takes O(N) extra storage and typical O(1) amortized update time for this bounded integer range. Retaining every summary would undo the memory benefit. It is not a no-heap firmware implementation, and a Python element uses more memory than four bytes. Configurable limits should reflect the deployed device's memory. For host measurement, use `tracemalloc` with the actual workload and separately check process RSS if needed.

**Try it:** Stream an increasing range and check that the window count stays fixed after warm-up. Then compare generator consumption with collecting all results into a list.
