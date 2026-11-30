# 08 · Debugging: keep the last useful events

![Block diagram for capturing bounded fault breadcrumbs](lab/flow.svg)

Flow: Observe event | Stamp elapsed time | Keep newest N | Inspect timeline

A field failure is easier to explain if you can recover the last few events in order. A **flight recorder** is a small in-memory event history. It avoids printing at every hot-path state transition and keeps output bounded when a sensor or link becomes noisy.

## Run it

From this folder (Python 3.10+):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo:

```text
#1 +10 ns link-down
#2 +20 ns timeout
#3 +30 ns recovered
Earlier events overwritten: 1
```

## Copy and adapt

Copy [lab/block.py](lab/block.py). Create a `FlightRecorder(capacity)` per component. Define a closed set of event codes your team can interpret, call `record(Event.TIMEOUT)`, and capture `snapshot()` when the system enters recovery. Use `seq` to order events that share a timestamp. `offset_ns` is elapsed time in this recorder, not UTC. Capacity violations, unrecognized codes, and a backwards injected clock raise `ValueError`. Tests use a fake clock; never sleep to check order.

**Limits:** The snapshot allocates up to N entries. It is not persistent, thread-safe, async-signal-safe, or a crash dump. Use one owner or externally synchronize access; an ISR needs target-specific storage and timing. Do not turn firmware diagnostics into a raw customer-data dump.

**Try it:** Change capacity to one, trigger two failures, and write a test for what the support engineer should see.
