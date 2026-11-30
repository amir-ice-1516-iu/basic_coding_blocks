from concurrent.futures import ThreadPoolExecutor
from threading import Barrier
import unittest

from block import Stock


class StockTests(unittest.TestCase):
    def test_contending_workers_do_not_overreserve(self):
        stock = Stock(13)
        gate = Barrier(8)

        def claim(_):
            gate.wait(5)
            return stock.reserve(3)

        with ThreadPoolExecutor(max_workers=8) as pool:
            self.assertEqual(sum(pool.map(claim, range(8))), 4)
        self.assertEqual(stock.remaining, 1)

    def test_failed_check_does_not_change_stock(self):
        stock = Stock(3)
        self.assertFalse(stock.reserve(4))
        self.assertEqual(stock.remaining, 3)
        self.assertTrue(stock.reserve(3))
        self.assertFalse(stock.reserve(1))

    def test_invalid_units_and_capacity(self):
        with self.assertRaises(ValueError):
            Stock(-1)
        stock = Stock(2)
        for units in [0, -1, True, 1.5]:
            with self.assertRaises(ValueError):
                stock.reserve(units)
        self.assertEqual(stock.remaining, 2)
