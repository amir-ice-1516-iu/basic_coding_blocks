import unittest

from block import ViewState, present_temperature


class PresenterTests(unittest.TestCase):
    def test_thresholds_and_hysteresis(self):
        state = ViewState(False, "No data")
        for value, alarm in [
            ("77", False), ("80", True), ("77", True),
            ("75", True), ("74.9", False),
        ]:
            with self.subTest(value=value):
                state = present_temperature(value, state)
                self.assertIs(state.alarm, alarm)
                self.assertEqual(state.error, "")

    def test_invalid_reading_keeps_last_state(self):
        active = present_temperature("80", ViewState(False, "No data"))
        for raw in ("not text", "nan", "inf", "251", "1" * 65):
            with self.subTest(raw=raw):
                invalid = present_temperature(raw, active)
                self.assertTrue(invalid.alarm)
                self.assertEqual(invalid.status, active.status)
                self.assertTrue(invalid.error)
        self.assertEqual(present_temperature("81", invalid).error, "")

    def test_invalid_thresholds(self):
        for lower, upper in ((80, 80), (80, 79), (75, float("inf"))):
            with self.subTest(lower=lower, upper=upper), self.assertRaises(ValueError):
                present_temperature("72", ViewState(False, ""), clear_below=lower, trip_at=upper)


if __name__ == "__main__":
    unittest.main()
