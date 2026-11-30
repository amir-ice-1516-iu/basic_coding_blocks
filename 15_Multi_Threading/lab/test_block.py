from contextlib import closing
import unittest

from block import bounded_map


class BoundedMapTests(unittest.TestCase):
    def test_input_is_consumed_lazily_and_in_order(self):
        requests = []

        def tracked_items():
            for i in range(10):
                requests.append(i)
                yield i

        with closing(bounded_map(str, tracked_items(), workers=2, max_in_flight=3)) as results:
            self.assertEqual(requests, [])
            self.assertEqual(next(results), "0")
            self.assertEqual(requests, [0, 1, 2])
            self.assertEqual(next(results), "1")
            self.assertEqual(requests, [0, 1, 2, 3])
            # Close, then the remaining input was not consumed.
        self.assertEqual(len(requests), 4)

    def test_error_at_ordered_result_and_empty_source(self):
        self.assertEqual(list(bounded_map(int, [])), [])
        values = bounded_map(int, ["1", "bad", "3"])
        self.assertEqual(next(values), 1)
        with self.assertRaises(ValueError):
            next(values)

    def test_invalid_limits_raise_on_iteration(self):
        for workers, maximum in [(0, 2), (1, 0), (True, 2)]:
            with self.subTest(workers=workers, max_in_flight=maximum):
                with self.assertRaises(ValueError):
                    next(bounded_map(str, ["1"], workers=workers, max_in_flight=maximum))
