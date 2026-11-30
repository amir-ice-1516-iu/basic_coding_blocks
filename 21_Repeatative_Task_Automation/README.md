# 21 · Automation: periodic jobs and safe process control

![A monotonic scheduler waits on a fixed grid, runs one job, and skips missed slots](lab/flow.svg)

A fixed-rate job should not drift by its own runtime. The scheduler measures elapsed time on a **monotonic clock**, which continues independently of corrections to the wall clock. It runs the first job immediately and skips expired slots.

## Run from this chapter

```sh
make -C lab demo test examples
```

The demo uses synthetic time and starts jobs at 0, 2000 and 4000 ms. A simulated job takes 1400 ms against a 1000 ms schedule. No test waits that long. Try `make -C lab run-04_graceful_stop` for the stop example.

| Entry | Example | Why it matters |
|---|---|---|
| 01 | [Run on a monotonic grid](lab/demo.c) | Avoid drift, run jobs sequentially, and skip overruns |
| 02 | [Cap exponential retries](lab/examples/02_capped_backoff.c) | Limit attempts and avoid runaway backoff arithmetic |
| 03 | [Guard against overlapping invocations](lab/examples/03_singleton_job.c) | Use an advisory lock shared by cooperating local processes |
| 04 | [Request a graceful stop](lab/examples/04_graceful_stop.c) | Do work and cleanup in the main path, not inside a signal handler |
| 05 | [Honor an overall run budget](lab/examples/05_run_budget.c) | Refuse a unit of work that would outlive a controlled window |

Copy `lab/block.h` and `lab/block.c`. Use `periodic_run` with the POSIX `periodic_monotonic` and `periodic_sleep_until` adapters or supply a fake clock/sleep pair for tests. Callback failures are returned unchanged. A successful wait that wakes before the deadline violates the adapter contract and returns `EIO`.

**Limits:** POSIX timers are not hard real time. The scheduler cannot interrupt a blocking job, and the example budget uses a known synthetic runtime; real I/O must enforce its own deadline. Add jitter and idempotency in a distributed retry policy. Advisory locks only coordinate cooperating processes on compatible filesystems; retain a stable lock inode in production.

**Try it:** Reduce simulated duration to 400 ms and confirm the job starts at 0, 1000 and 2000 ms without drifting.
