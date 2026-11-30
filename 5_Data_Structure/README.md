# 05 · Bound a duplicate filter with a small LRU array

![Look up an event ID, refresh it when present, and evict the oldest one if space is needed.](lab/flow.svg)

A device that retries messages after reconnect may receive duplicates.
This least-recently-used (LRU) window keeps a bounded number of recent
numeric IDs in caller-owned memory without allocating from the heap.

From this chapter, run `make -C lab demo test examples`. The demo classifies **1 new,
2 new, 1 repeat, 3 new, 2 new**. Refreshing 1 before 3 arrives evicts 2.

## Five industry patterns to run

Run the primary demo with `make -C lab demo` and all four additional
examples with `make -C lab examples`. Each checks its expected result.

1. **[Bounded LRU event window](lab/demo.c)**: Filter recent duplicate IDs using bounded caller-owned memory.
2. **[Fixed ring FIFO](lab/examples/02_fixed_fifo.c)**: Preserve ordering across wrap without overriding a full queue.
3. **[Dirty-channel bitset](lab/examples/03_bitset.c)**: Store 32 flags in four bytes with a checked bit index.
4. **[Min-priority heap](lab/examples/04_min_priority_heap.c)**: Pop the smallest key first without allocating from the heap.
5. **[Fixed slot pool](lab/examples/05_fixed_slot_allocator.c)**: Acquire bounded slots and reject double release; a generation counter is needed for stale-handle protection.

## Copy into a project

Copy [block.h](lab/block.h) and [block.c](lab/block.c). Allocate a
`uint32_t storage[N]` array that outlives the state. Call
`cb_recent_init(&recent, storage, N)`, and only use it if this returns true.
`cb_recent_observe(&recent, id)` returns new, repeat, or invalid state.
Zero is a valid ID. Oldest IDs start at index 0; on a repeat, the code
moves that entry to the newest end. Scope and design your IDs so distinct
events do not share an ID within the window.

**Limit:** The maximum work per observation is O(capacity), including a
bounded array shift; choose a small window and measure worst-case timing.
State belongs to one execution context unless your integration adds locking.
Evicted IDs can be accepted again. This is neither an exactly-once protocol
nor a durable or time-based deduplication system.

**Try it:** Change the window from two to three entries. Predict whether
the last event is new, then confirm with a test.

[Runnable demo](lab/demo.c) · [Tests](lab/test_block.c)
