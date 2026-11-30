import unittest

from block import run_batch, sample_score


class BatchTests(unittest.TestCase):
    def test_results_match_and_preserve_order(self):
        for backend in ("thread", "process"):
            with self.subTest(backend=backend):
                self.assertEqual(run_batch(sample_score, [4, 0, 3], backend=backend), [14, 0, 5])

    def test_job_failure_propagates_in_both_backends(self):
        for backend in ("thread", "process"):
            with self.subTest(backend=backend):
                with self.assertRaisesRegex(ValueError, "nonnegative"):
                    run_batch(sample_score, [1, -1], backend=backend)

    def test_invalid_backends_and_worker_limits(self):
        with self.assertRaises(ValueError):
            run_batch(sample_score, [], backend="unknown")
        with self.assertRaises(ValueError):
            run_batch(sample_score, [1], backend="thread", workers=0)
        self.assertEqual(run_batch(sample_score, [], backend="process"), [])
