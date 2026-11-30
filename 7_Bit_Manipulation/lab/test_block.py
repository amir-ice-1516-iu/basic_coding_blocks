import unittest

from block import Field, extract, insert


class BitFieldTests(unittest.TestCase):
    def test_roundtrip_and_neighbor_preservation(self):
        field = Field(4, 3)
        for value in range(8):
            initial = 0xA55A
            output = insert(initial, field, value)
            self.assertEqual(extract(output, field), value)
            self.assertEqual((initial ^ output) & ~field.mask, 0)

    def test_word_edges(self):
        self.assertEqual(insert(0, Field(15, 1), 1), 0x8000)
        self.assertEqual(insert(0xFFFF, Field(0, 16), 0), 0)

    def test_invalid_field_word_and_value(self):
        for shift, width in ((-1, 1), (15, 2), (0, 0), (False, 1)):
            with self.subTest(shift=shift, width=width), self.assertRaises(ValueError):
                Field(shift, width)
        for word in (-1, 65536, True):
            with self.subTest(word=word), self.assertRaises(ValueError):
                extract(word, Field(0, 1))
        for value in (-1, 8, 1.0):
            with self.subTest(value=value), self.assertRaises(ValueError):
                insert(0, Field(4, 3), value)
