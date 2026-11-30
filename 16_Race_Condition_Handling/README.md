# 16 · Race conditions: make check-and-update atomic

![A mutex covers both the capacity check and the decrement](lab/flow.svg)

Two callers can observe a free resource before either reserves it. Guard the **check and update together**, not just the decrement. `stock_take` holds one mutex over the whole decision.

```sh
make -C lab demo test
```

From this folder, expect `accepted=2 remaining=0`. The test releases eight threads into a contested reservation and checks that stock never goes below zero.

## Copy and adapt

Copy `lab/block.h` and `lab/block.c`; link `-pthread`. After successful `stock_init`, share exactly one object by reference. `stock_take(n)` returns status 0 with `accepted=false` on insufficient stock, not an application error. Zero units is invalid. `stock_remaining` is only a snapshot: never check it separately as a substitute for `stock_take`. When every caller has stopped, destroy the mutex. A live mutex cannot be copied or used across processes with these defaults.

The operation does no I/O under lock. For multiple hosts or persisted inventory, use a storage transaction with a conditional update. An ISR cannot take this ordinary POSIX mutex. Do not sign off on a synchronization design from one stress test alone.

**Try it:** with 13 units and eight requests of three units, predict how many win and how many units remain.

## Five runnable examples

Run them all from this folder with `make -C lab demo examples test`. The short demonstrations use assertions to check known outcomes; they are not drop-in service loops. Keep assertions enabled when running them. When adapting a demonstration, handle runtime errors explicitly.

| # | Entry | Industry pattern |
|---|---|---|
| 1 | [Atomic reservation](lab/demo.c) | Hold one lock across check and update; verify contending reservations in tests. |
| 2 | [Consistent snapshot](lab/examples/02_consistent_snapshot.c) | Copy correlated fields under one lock so readers do not mix revisions. |
| 3 | [Global lock order](lab/examples/03_lock_order.c) | Acquire two locks in one order even when the business direction reverses. |
| 4 | [Atomic maximum](lab/examples/04_atomic_max.c) | Use compare-and-exchange for one independent metric; relaxed ordering does not publish other data. |
| 5 | [Try-lock deferral](lab/examples/05_trylock_defer.c) | Keep the old cached value when a noncritical read would block. |
