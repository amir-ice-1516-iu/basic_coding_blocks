# 15 · Multithreading: bound both workers and pending work

![A submitter accepts work only while the fixed queue has space, and shutdown drains accepted jobs](lab/flow.svg)

A worker limit controls parallelism; a queue limit controls pending work and memory. Here submit returns `EAGAIN` if the pending ring is full. Each worker dequeues under a mutex, unlocks, then runs the callback, so a slow job does not hold the queue lock. Shutdown drains accepted work and joins the threads.

```sh
make -C lab demo test
```

From this folder, expect `completed=4`. The test parks the worker while it fills the queue, so it checks backpressure deterministically.

## Copy and adapt

Copy `lab/block.h` and `lab/block.c`; link `-pthread`. This teaching limit is four workers and eight queued entries, with smaller limits chosen at initialization. Queue entries borrow a context pointer until the callback returns. Keep each context alive and guard shared data. Multiple submitters may race with each other; stop and join all submitters before the owner shuts down the pool. Never submit, destroy or restart through an object until its init call has returned successfully; never copy it. Callbacks must return within an application deadline and must not call shutdown or cancel/exit a worker.

Queue acceptance is FIFO, but execution finish order is not. Nothing here retries failed work, grows storage or provides hard real-time guarantees. For an overloaded gateway, decide whether `EAGAIN` means shed the sample, persist it, or delay a producer with a separate bounded policy.

**Try it:** lower the queue capacity to one and explain why one running job plus one queued job can coexist.

## Five runnable examples

Run them all from this folder with `make -C lab demo examples test`. The short demonstrations use assertions to check known outcomes; they are not drop-in service loops. Keep assertions enabled when running them. When adapting a demonstration, handle runtime errors explicitly.

| # | Entry | Industry pattern |
|---|---|---|
| 1 | [Bounded pool](lab/demo.c) | Bound worker count and pending queue, then drain and join. |
| 2 | [Ordered results](lab/examples/02_ordered_results.c) | Assign output slots before submission; joins make them safe to read. |
| 3 | [Batch reduction](lab/examples/03_batch_reduce.c) | Aggregate locally and reduce after joining, avoiding a lock per sample. |
| 4 | [Result status](lab/examples/04_result_status.c) | Distinguish queue acceptance from job success and retain the result only on success. |
| 5 | [Backpressure policy](lab/examples/05_backpressure_policy.c) | Use an explicit drop policy for a low-priority sample; count the drop. |
