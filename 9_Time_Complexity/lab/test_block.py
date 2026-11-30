import unittest

from block import Sample, SampleIndex


class SampleIndexTests(unittest.TestCase):
    def test_unsorted_input_and_half_open_bounds(self):
        rows = [Sample(30, 30.0), Sample(10, 10.0), Sample(20, 20.0)]
        index = SampleIndex(rows)
        rows.clear()
        self.assertEqual([r.ts_ms for r in index.range(10, 30)], [10, 20])
        self.assertEqual(list(index.range(20, 20)), [])
        self.assertEqual(list(index.range(31, 40)), [])

    def test_matches_naive_scan_across_boundary_values(self):
        rows = tuple(Sample(i, float(i)) for i in (1, 3, 5, 7, 9))
        index = SampleIndex(reversed(rows))
        for start in range(11):
            for stop in range(start, 11):
                self.assertEqual(list(index.range(start, stop)),
                                 [x for x in rows if start <= x.ts_ms < stop])

    def test_rejects_duplicate_and_reversed_queries(self):
        with self.assertRaisesRegex(ValueError, "duplicate"):
            SampleIndex([Sample(1, 2.0), Sample(1, 3.0)])
        with self.assertRaisesRegex(ValueError, "start"):
            SampleIndex([]).range(5, 2)

    def test_bad_ts_or_value(self):
        for timestamp, value in ((-1, 1), (True, 1), (1, float("inf")), (1, float("nan"))):
            with self.subTest(timestamp=timestamp, value=value), self.assertRaises(ValueError):
                Sample(timestamp, value)
