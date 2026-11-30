"""Fixed-rate schedule with skipped overruns and injectable time."""
import time
from collections.abc import Callable


def run_periodic(
    job: Callable[[], None],
    *,
    period_ns: int,
    runs: int,
    clock_ns: Callable[[], int] = time.monotonic_ns,
    sleep: Callable[[float], None] = time.sleep,
) -> None:
    """Run immediately, then on a monotonic grid; never overlap or catch up."""
    if type(period_ns) is not int or not 0 < period_ns <= 86_400_000_000_000:
        raise ValueError("period_ns must be an integer in (0, one day]")
    if type(runs) is not int or runs < 0:
        raise ValueError("runs must be a nonnegative integer")
    if runs == 0:
        return
    deadline = clock_ns()
    for index in range(runs):
        remaining_ns = deadline - clock_ns()
        while remaining_ns > 0:
            sleep(remaining_ns / 1_000_000_000)
            remaining_ns = deadline - clock_ns()
        job()
        if index + 1 == runs:
            break
        deadline += period_ns
        now = clock_ns()
        if now > deadline:
            # Move to the first grid point at or after now, not now + period.
            overdue = now - deadline
            deadline += ((overdue + period_ns - 1) // period_ns) * period_ns


if __name__ == "__main__":
    now = [0]

    def demo_job() -> None:
        print(f"sample at {now[0] // 1_000_000_000}s")
        now[0] += 1_400_000_000

    def demo_sleep(seconds: float) -> None:
        now[0] += round(seconds * 1_000_000_000)

    run_periodic(demo_job, period_ns=1_000_000_000, runs=3,
                 clock_ns=lambda: now[0], sleep=demo_sleep)
