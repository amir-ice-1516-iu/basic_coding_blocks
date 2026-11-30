import unittest
from block import Reading, table_rows


class TableTests(unittest.TestCase):
    def test_formats_stably_and_keeps_missing_distinct(self):
        self.assertEqual(table_rows([Reading("B", None, True), Reading("A", 0, True)]),
                         (("A", "0.00", "Alarm"), ("B", "—", "No data")))

    def test_invalid_reading_and_sensor_name(self):
        for row in [Reading("A", float("nan")), Reading("A", float("inf")),
                    Reading("\n", 1), Reading("", 1)]:
            with self.subTest(row=row), self.assertRaises(ValueError):
                table_rows([row])

    def test_duplicate_and_budget(self):
        with self.assertRaises(ValueError):
            table_rows([Reading("A", 1), Reading("A", 2)])
        with self.assertRaises(ValueError):
            table_rows([Reading("A", 1), Reading("B", 2)], maximum=1)
        with self.assertRaises(ValueError):
            table_rows([], maximum=0)

    def test_empty_and_generator(self):
        self.assertEqual(table_rows([]), ())
        self.assertEqual(table_rows(Reading(x, 1) for x in ["B", "A"])[0][0], "A")
