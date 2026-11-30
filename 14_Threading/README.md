# 14 · Threading: explicit worker startup and shutdown

![The owner creates a worker, requests a cooperative stop, joins and obtains the job result](lab/flow.svg)

A POSIX thread lets one job keep running while the caller performs other work. This example manages **one** joinable worker; its job polls a C atomic stop flag. A request signals intent: it does not force the worker to stop.

```sh
make -C lab demo test
```

From this folder, expect `worker joined: 7`. The job returns a separate result from the POSIX thread operations. No hardware is needed.

## Copy and adapt

Copy `lab/block.h` and `lab/block.c`; link with `-pthread`. Zero-initialize the worker, then let one owner serialize lifecycle operations. A valid start returns 0; an already-running start returns `EBUSY`. The same object can be started again after a successful join. Keep its address and callback context stable through join. A worker callback reads the flag with `atomic_load_explicit(stop, memory_order_relaxed)`; that is enough for the flag only, not to publish unrelated state. `stop_worker_join` blocks and copies the job result only on success.

Give real I/O a timeout or a wake-up FD. Do not use `pthread_cancel` or `pthread_exit` with this example, or join from the worker itself. A callback that does not return can block shutdown indefinitely. For an MCU/RTOS, map the lifecycle to native task notifications rather than using this POSIX code.

**Try it:** make the job return a negative application error and verify that join itself still succeeds.

## Five runnable examples

Run them all from this folder with `make -C lab demo examples test`. The short demonstrations use assertions to check known outcomes; they are not drop-in service loops. Keep assertions enabled when running them. When adapting a demonstration, handle runtime errors explicitly.

| # | Entry | Industry pattern |
|---|---|---|
| 1 | [Joinable worker](lab/demo.c) | Signal cooperative stop, join, and read the independent job result. |
| 2 | [Wake on stop](lab/examples/02_wake_on_stop.c) | Use a condition-variable predicate; demonstrates no lost notification if stop comes early. |
| 3 | [Thread-local sequence](lab/examples/03_thread_local_state.c) | Give each thread private scratch state; do not use it as a global ordering source. |
| 4 | [Periodic deadlines](lab/examples/04_periodic_deadline.c) | Normalize a nanosecond carry and use absolute monotonic wakeups; real products need a missed-deadline policy. |
| 5 | [One-slot mailbox](lab/examples/05_one_slot_mailbox.c) | Make ownership explicit: full rejects overwrite and one consumer reads under a mutex. |
