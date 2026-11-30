import unittest

from block import run_periodic

SECOND = 1_000_000_000


class FakeTime:
    now = 0

    def clock(self):
        return self.now

    def early_sleep(self, seconds):
        self.now += max(1, round(seconds * SECOND) // 2)


class ScheduleTests(unittest.TestCase):
    def test_grid_and_early_wake(self):
        time = FakeTime()
        starts = []

        def job():
            starts.append(time.now)
            time.now += SECOND // 3

        run_periodic(job, period_ns=SECOND, runs=4,
                     clock_ns=time.clock, sleep=time.early_sleep)
        self.assertEqual(starts, [0, SECOND, 2 * SECOND, 3 * SECOND])

    def test_skip_overruns_not_exact_boundary(self):
        time = FakeTime()
        starts = []

        def job():
            starts.append(time.now)
            time.now += int(2.5 * SECOND) if len(starts) == 1 else SECOND

        run_periodic(job, period_ns=SECOND, runs=3,
                     clock_ns=time.clock, sleep=time.early_sleep)
        self.assertEqual(starts, [0, 3 * SECOND, 4 * SECOND])

    def test_failure_propagates_without_retry_and_zero_has_no_side_effect(self):
        def job():
            raise RuntimeError("failed")

        run_periodic(job, period_ns=SECOND, runs=0)
        with self.assertRaisesRegex(RuntimeError, "failed"):
            run_periodic(job, period_ns=SECOND, runs=3)

    def test_reject_invalid_schedule(self):
        for period_ns, runs in ((0, 2), (True, 2), (SECOND, -1)):
            with self.assertRaises(ValueError):
                run_periodic(lambda: None, period_ns=period_ns, runs=runs)
