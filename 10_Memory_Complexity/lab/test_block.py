from itertools import count, islice
import unittest

from block import Summary, rolling_summary


class RollingTests(unittest.TestCase):
    def test_negative_samples_warmup_and_eviction(self):
        rows = list(rolling_summary(iter((4, -2, 6, 0)), width=2))
        self.assertEqual(rows, [Summary(1, 4), Summary(2, 2), Summary(2, 4), Summary(2, 6)])
        self.assertEqual(rows[-1].mean, 3.0)

    def test_matches_reference_and_does_not_materialize_infinite_input(self):
        rows = list(islice(rolling_summary(count(), width=4), 1000))
        self.assertEqual(len(rows), 1000)
        self.assertEqual(rows[-1], Summary(4, 996 + 997 + 998 + 999))

    def test_empty_and_width_one(self):
        self.assertEqual(list(rolling_summary([], width=1)), [])
        self.assertEqual(list(rolling_summary([-8, 9], width=1)),
                         [Summary(1, -8), Summary(1, 9)])

    def test_rejects_bad_config_and_sample_at_iteration(self):
        for width in (0, 1_000_001, True):
            with self.subTest(width=width), self.assertRaises(ValueError):
                next(rolling_summary([3], width))
        for value in (1.0, -2147483649, 2147483648, True):
            with self.subTest(value=value), self.assertRaises(ValueError):
                next(rolling_summary([value], 1))
