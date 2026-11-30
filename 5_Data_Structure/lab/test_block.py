import unittest

from block import RecentEvents


class RecentEventsTests(unittest.TestCase):
    def test_duplicate_refreshes_recentness(self):
        cache = RecentEvents(2)
        self.assertTrue(cache.observe("A"))
        self.assertTrue(cache.observe("B"))
        self.assertFalse(cache.observe("A"))
        self.assertTrue(cache.observe("C"))  # Evicts B, not A.
        self.assertFalse(cache.observe("A"))
        self.assertTrue(cache.observe("B"))
        self.assertEqual(len(cache), 2)

    def test_capacity_one_reaccepts_evicted_id(self):
        cache = RecentEvents(1)
        self.assertTrue(cache.observe("A"))
        self.assertFalse(cache.observe("A"))
        self.assertTrue(cache.observe("B"))
        self.assertTrue(cache.observe("A"))

    def test_bad_ids_do_not_modify_cache(self):
        cache = RecentEvents(1)
        cache.observe("A")
        for event_id in ("", 123, "x" * 65):
            with self.subTest(event_id=event_id), self.assertRaises(ValueError):
                cache.observe(event_id)
        self.assertFalse(cache.observe("A"))

    def test_invalid_capacity(self):
        for capacity in (0, -1, False, 1.5):
            with self.subTest(capacity=capacity), self.assertRaises(ValueError):
                RecentEvents(capacity)


if __name__ == "__main__":
    unittest.main()
