# 09 · Time complexity: use binary search for a time window

![Validate a sorted snapshot and use two lower-bound searches](lab/flow.svg)

Repeatedly scanning an entire timestamp snapshot wastes time when you already have sorted data. Two binary searches identify the span of array indexes you want, then you only visit the matching rows.

## Run it (Linux or WSL, C11 compiler and Make)

```sh
make -C lab demo test
```

The demo prints `200 ms: 19` and `200 ms: 20`. The stop timestamp 300 is excluded, and equal timestamps are preserved.

## Copy and adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c). Initialize a `cb_time_index` with a non-decreasing array of `cb_sample` values; `cb_index_init()` rejects unsorted input in O(n). It borrows the array without copying. `cb_index_range()` returns a half-open span of indexes in O(log n); reading its k rows takes O(k). Results are empty when the interval cannot match anything, and `false` indicates a reversed interval or invalid argument. An empty index may use a null array.

**Integration limits:** Callers must supply real storage for the given length. Keep the array alive and unchanged; do not update it from another thread during queries. The code does not sort or lock, and the O(n) validation may outweigh the search savings for one-time queries. Times must share a consistent unit and epoch.

**Try it:** Add a sample at the start boundary and confirm it appears in an inclusive-start window but not in an empty one.

## Five C entries

Run the four extra entries with `make -C lab examples`. Each executable performs
its own checks and returns nonzero on a failed check.

| Entry | Industry use and guardrail |
| --- | --- |
| 01 · [Timestamp range index](lab/demo.c) | Compare one-time sorted-array validation versus repeated binary queries. |
| 02 · [Linear merge](lab/examples/02_sorted_merge.c) | Merge two sorted non-overlapping input/output arrays in one pass; preserve equal entries. |
| 03 · [Direct lookup table](lab/examples/03_direct_lookup.c) | Map a bounded dense ID range to descriptors in constant time. Sparse ranges favor a different structure. |
| 04 · [Prefix range totals](lab/examples/04_prefix_totals.c) | Precompute totals once and query with subtraction. Protect sum and difference against overflow for larger datasets. |
| 05 · [Fixed-bucket histogram](lab/examples/05_histogram.c) | Count status codes with one pass and fixed storage, including an invalid bucket. |
