import unittest
from block import classify


class TriageTests(unittest.TestCase):
    def test_normalization_and_exact_tokens(self):
        self.assertEqual(classify("ＴＩＭＥＯＵＴ!")[0], "network")
        self.assertIsNone(classify("timeouts")[0])

    def test_unknown_and_tie(self):
        self.assertIsNone(classify("unknown")[0])
        self.assertIsNone(classify("disk offline")[0])

    def test_repeated_tokens_do_not_dominate(self):
        label, scores = classify("battery battery battery disk filesystem")
        self.assertEqual(label, "storage")
        self.assertEqual(scores["power"], 1)

    def test_bounds(self):
        classify(" " * 4096)
        with self.assertRaises(ValueError):
            classify("x" * 4097)

    def test_wrong_input_type(self):
        with self.assertRaises(TypeError):
            classify(None)
