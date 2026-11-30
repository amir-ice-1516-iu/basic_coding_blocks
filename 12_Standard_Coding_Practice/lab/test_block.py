import unittest

from block import Policy, Reading, Verdict, evaluate, evaluate_and_report


class PracticeTests(unittest.TestCase):
    policy = Policy(500, 70_000)

    def test_inclusive_temperature_and_time_edges(self):
        self.assertIs(evaluate(Reading(500, 70_000), self.policy), Verdict.ALERT)
        self.assertIs(evaluate(Reading(501, 70_000), self.policy), Verdict.REVIEW)
        self.assertIs(evaluate(Reading(500, 69_999), self.policy), Verdict.NO_ACTION)

    def test_one_emission_only_for_actionable_verdict(self):
        sent = []
        for item in (Reading(100, 65_000), Reading(100, 70_000), Reading(501, 71_000)):
            evaluate_and_report(item, self.policy, emit=sent.append)
        self.assertEqual(sent, [Verdict.ALERT, Verdict.REVIEW])

    def test_transport_failure_propagates(self):
        def unavailable(_):
            raise OSError("unavailable")
        with self.assertRaisesRegex(OSError, "unavailable"):
            evaluate_and_report(Reading(100, 70_000), self.policy, emit=unavailable)

    def test_validate_ranges_at_boundary(self):
        for maker, args in ((Policy, (0, 0)), (Policy, (500, -100_001)),
                            (Reading, (-1, 0)), (Reading, (0, True))):
            with self.subTest(maker=maker, args=args), self.assertRaises(ValueError):
                maker(*args)
