# 21 · Task automation: run on a monotonic schedule

![A periodic job schedules on a fixed grid and skips missed slots after an overrun.](lab/flow.svg)

Flow: Take monotonic time | Wait for grid slot | Run one job | Skip missed slots

**What you learn.** Use a monotonic clock for elapsed time, because setting the wall clock should not change an interval. A fixed-rate polling loop runs on a grid instead of sleeping a full period after each job. This block runs jobs sequentially and skips expired slots after a long execution.

## Run from this folder

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The fake-clock demo prints `sample at 0s`, `sample at 2s`, and `sample at 4s`. Each simulated job takes 1.4 seconds against a one-second schedule, which makes the skipped slots visible without waiting.

## Copy into a project

Copy `lab/block.py` after reviewing the repository licence. Supply a callable, the period in nanoseconds and a finite run count. The first run starts immediately; a zero count does nothing. Input validation raises `ValueError`. A job exception propagates unchanged so the caller can apply an explicit policy. Set time bounds on I/O inside the job. To test a schedule, inject a monotonically advancing clock and matching sleep function rather than using real time.

**Limits.** This does not provide hard real-time deadlines, distributed locks, cancellation or a durable job queue. An OS wake-up may be late. Business schedules such as “at 08:00 every Monday” need a calendar-aware timer instead.

**Try it.** Change the demo job duration to 0.4 seconds and predict the three timestamps. Then write a test with the first job ending at exactly one period.
