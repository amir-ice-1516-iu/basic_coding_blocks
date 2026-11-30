import unittest
from decimal import Decimal
from block import Limits, parse_limits


class FormTests(unittest.TestCase):
    def test_trim_and_exact_decimal(self):
        self.assertEqual(parse_limits(" 2.01 ", "8"), Limits(Decimal("2.01"), Decimal("8")))

    def test_range_and_order(self):
        for low, high in [("-51", "8"), ("8", "8"), ("9", "8"), ("0", "151")]:
            with self.subTest(low=low, high=high), self.assertRaises(ValueError):
                parse_limits(low, high)

    def test_invalid_special_values(self):
        for text in ["", "NaN", "1_0", "1e1", "2.001", "1,0", "9" * 17]:
            with self.subTest(text=text), self.assertRaises(ValueError):
                parse_limits(text, "150")

    def test_boundary_values(self):
        self.assertEqual(parse_limits("-50", "150").high, Decimal("150"))
