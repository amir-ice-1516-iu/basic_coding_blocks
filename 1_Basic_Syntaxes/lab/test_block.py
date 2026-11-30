import unittest
from dataclasses import FrozenInstanceError

from block import PollConfig, parse_config


class PollConfigTests(unittest.TestCase):
    def test_required_and_defaults(self):
        self.assertEqual(parse_config({"period_ms": 10}), PollConfig(10, 8, True))

    def test_valid_disabled_with_max_batch(self):
        self.assertEqual(
            parse_config({"period_ms": 60_000, "batch_size": 256, "enabled": False}),
            PollConfig(60_000, 256, False),
        )

    def test_missing_and_misspelled_fields(self):
        with self.assertRaisesRegex(ValueError, "required"):
            parse_config({})
        with self.assertRaisesRegex(ValueError, "unknown"):
            parse_config({"period_ms": 100, "batch_szie": 2})

    def test_booleans_strings_and_out_of_range_are_rejected(self):
        for value in (False, "100", 9, 60_001, 100.0):
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, "period_ms"):
                parse_config({"period_ms": value})
        with self.assertRaisesRegex(ValueError, "enabled"):
            parse_config({"period_ms": 100, "enabled": 1})

    def test_invalid_configuration_shape(self):
        for raw in ([], {1: "value"}, None):
            with self.subTest(raw=raw), self.assertRaisesRegex(ValueError, "mapping"):
                parse_config(raw)

    def test_immutable(self):
        cfg = parse_config({"period_ms": 100})
        with self.assertRaises(FrozenInstanceError):
            cfg.period_ms = 20


if __name__ == "__main__":
    unittest.main()
