# 12 · Coding practice: separate decisions from I/O

![Block diagram for a validated, testable sensor decision and injected side effect](lab/flow.svg)

Flow: Validate units | Evaluate rules | Select verdict | Emit if actionable

This is a **functional core, imperative shell** pattern. Pass explicit data to a pure decision function, then let the calling layer decide what to do. Engineers can test thresholds without waiting for a real sensor or sending a real message.

## Run it

From this folder (Python 3.10+):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected, one per line: `no-action`, `alert`, `review`.

## Copy and adapt

Copy [lab/block.py](lab/block.py) and keep its regression tests. Create `Policy(max_data_age_ms, high_milli_c)` and pass `Reading(age_ms, milli_c)` to `evaluate()`. Invalid units/ranges raise `ValueError` during construction. A stale sample takes precedence over a temperature alarm, so an old hot measurement produces `review`, not a current alarm. The time and temperature boundary behavior is explicit in the tests.

Supply `emit=` only at the edge, for example a queue adapter. Keep the function free of global configuration, import-time I/O, network calls, and sleep. `evaluate_and_report()` calls the adapter at most once for **that invocation**; it does not promise once-only delivery across repeated readings or crashes. Adapter errors propagate rather than disappearing.

**Limits:** This lab has no hysteresis, deduplication, sensor trust, or safety certification. Use a monotonic time source to calculate age; do not wire it directly to machinery or staff safety alarms.

**Try it:** Add a low-battery verdict and test what happens when both thresholds would trigger. Document which verdict wins and why.
