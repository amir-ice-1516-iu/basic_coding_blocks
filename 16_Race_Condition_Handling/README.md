# 16 · Race conditions: lock the check and the update together

![Contending workers share one lock around the stock check and decrement](lab/flow.svg)

Flow: Request units | Take stock lock | Check and subtract | Release stock lock

![Animated walkthrough of race-condition locking](lab/walkthrough.gif)

Two workers can both see one free item before either subtracts it. That is a race in “check, then act,” even if individual operations appear atomic. Here `Stock.reserve` holds the same lock for both steps, treating them as one decision.

**Use this for:** in-process quotas or resource reservation when several threads share one object. Do not hold this lock while making slow I/O calls or calling unknown application code.

## Run it

From this folder with Python 3.10+:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The demo prints `accepted=2 remaining=0`. The test makes eight workers reach the reservation together with a barrier. Which workers win is unspecified.

## Copy and adapt

Copy `lab/block.py` and the tests. `Stock(available)` accepts a nonnegative integer. `reserve(units)` requires a positive integer; malformed inputs raise `ValueError`. It returns false with no state change when capacity is insufficient. `remaining` is a snapshot, not a promise that a later reservation succeeds; never replace `reserve` with a separate read and write.

This lock only protects threads sharing **this instance**. It is neither durable nor a multi-process lock, and it does not guarantee fairness. For multiple workers on different processes or hosts, use a database transaction or another storage layer with atomic conditions. Do not try to fix a race with sleeps or the GIL.

**Try it:** start with 13 units and ask eight workers to reserve three each. Predict the accepted count and remainder before running the test.
