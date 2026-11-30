# 10 · Memory complexity: a rolling window with no heap

![Stream one sample at a time through a fixed-memory running sum](lab/flow.svg)

A sensor stream can run forever. A rolling aggregate keeps only the last N samples, subtracts the one leaving the window, and adds the incoming sample without rescanning the buffer.

## Run it (Linux or WSL, C11 compiler and Make)

```sh
make -C lab demo test
```

The demo starts with `n=1 sum=1000` and ends with `n=3 sum=3400`. The earlier readings are no longer in the last-three-sample window.

## Copy and adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c). Allocate an `int32_t` array, pass the number of slots (not bytes) to `cb_window_init()`, then call `cb_window_push()` with each measurement. A successful result contains the exact signed 64-bit sum and count. Before the window fills, the count is smaller than its capacity. Divide only after success; use an explicit rounding rule if returning fixed-point results.

**Integration limits:** Backing storage is O(N), update work is O(1), and the algorithm performs no allocation after startup. The width limit ensures all valid sums fit in `int64_t`; actual hardware may require a much smaller width selected from a RAM budget. One owner only; do not expose the changing state directly to another task. This window is sample-based, not a time interval.

**Try it:** Reduce the window to one, then test the first overwrite using alternating positive and negative readings.

## Five C entries

Run the four extra entries with `make -C lab examples`. Each executable performs
its own checks and returns nonzero on a failed check.

| Entry | Industry use and guardrail |
| --- | --- |
| 01 · [Fixed rolling window](lab/demo.c) | Maintain a rolling sum with caller-owned storage and no heap. |
| 02 · [Fixed object pool](lab/examples/02_object_pool.c) | Reuse a slot and reject stale generation handles, including double release. Single owner. |
| 03 · [Borrowed payload](lab/examples/03_borrowed_slice.c) | Validate once and keep a view into the receive buffer. Preserve backing storage until consumption. |
| 04 · [Byte scratch arena](lab/examples/04_scratch_arena.c) | Allocate variable-length byte slices from fixed storage. Reset invalidates prior slices; this is not an object allocator. |
| 05 · [Fixed scratch streaming](lab/examples/05_chunked_checksum.c) | Process chunks without collecting all input; the toy modulo sum is only a streaming demonstration, not a strong integrity check. |
