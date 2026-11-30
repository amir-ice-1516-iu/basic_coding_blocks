import itertools
import unittest

from block import downtime, merge_intervals


class IntervalTests(unittest.TestCase):
    def test_unsorted_nested_adjacent_and_empty_intervals(self):
        original = [(8, 10), (0, 4), (2, 3), (4, 8), (12, 12)]
        copy = original.copy()
        self.assertEqual(merge_intervals(original), [(0, 10)])
        self.assertEqual(original, copy)

    def test_zero_or_nonoverlapping(self):
        self.assertEqual(downtime([]), 0)
        self.assertEqual(downtime([(10, 10), (0, 1), (3, 4)]), 2)

    def test_bad_bounds(self):
        for interval in ((4, 2), (-1, 4), (0, True), (0, 1.0)):
            with self.subTest(interval=interval), self.assertRaises(ValueError):
                merge_intervals([interval])

    def test_small_model_cross_check(self):
        options = [(a, b) for a in range(4) for b in range(a, 4)]
        for sample in itertools.product(options, repeat=3):
            occupied = {tick for start, end in sample for tick in range(start, end)}
            self.assertEqual(downtime(iter(sample)), len(occupied))


if __name__ == "__main__":
    unittest.main()
