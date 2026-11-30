# 05 · Detect repeated events with a bounded LRU window

![An event identity is looked up, moved to most-recent use when repeated, or inserted with eviction when capacity is reached](lab/flow.svg)

Flow: Get event ID | Look up in map | Mark most recent | Evict oldest if full

A collector often receives duplicate notifications after a reconnect.
An in-memory least-recently-used (LRU) window can cheaply filter the common
case without letting a set grow forever. An ordered map combines identity
lookup with a deliberate eviction policy.

**Run from this folder** (Python 3.10+, standard library):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo: `sensor-1`, `sensor-2`, then `sensor-1` as a repeat.
`sensor-3` evicts `sensor-2`, so the final `sensor-2` is accepted as new.

## Copy and adapt

Copy [block.py](lab/block.py). Create `RecentEvents(capacity=256)` and
call `observe(event_id)` for each candidate. A new ID returns true, and a
duplicate returns false and refreshes its position. Negative or zero
capacity and invalid IDs raise `ValueError`. Choose a stable, bounded ID
that distinguishes different events from the same device.

Memory is bounded by the configured capacity and ID length. Hash-map
lookup and ordered-map updates are expected to be constant time in this
application. This is not a permanent database, time window, cross-process
lock, or exactly-once guarantee. Share only with external synchronization,
and use a durable unique key when side effects cannot be repeated.

**Try it:** Change the demo capacity to three. Predict the final output, then
write the expectation as a test.

[See the tests](lab/test_block.py).
