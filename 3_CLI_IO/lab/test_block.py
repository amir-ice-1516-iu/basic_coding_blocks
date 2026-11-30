from contextlib import redirect_stderr, redirect_stdout
import io
import unittest

from block import classify, main


class AlarmCliTests(unittest.TestCase):
    def invoke(self, argv):
        out = io.StringIO()
        with redirect_stdout(out):
            status = main(argv)
        return status, out.getvalue()

    def test_inclusive_limits(self):
        self.assertEqual(classify(10, 10, 30), "OK")
        self.assertEqual(classify(30, 10, 30), "OK")
        self.assertEqual(self.invoke(["-4", "--min", "-4"]), (0, "OK\n"))

    def test_purposeful_exit_status_distinguishes_alarm(self):
        self.assertEqual(self.invoke(["35"]), (1, "HIGH\n"))
        self.assertEqual(self.invoke(["0"]), (1, "LOW\n"))

    def test_bad_cli_inputs_use_usage_status(self):
        for argv in ([], ["1_000"], ["9999999"], ["3", "--min", "5", "--max", "4"],
                     ["5", "--mi", "4"], ["５"]):
            with self.subTest(argv=argv):
                diagnostics = io.StringIO()
                with redirect_stderr(diagnostics), self.assertRaises(SystemExit) as caught:
                    main(argv)
                self.assertEqual(caught.exception.code, 2)
                self.assertIn("error:", diagnostics.getvalue())

    def test_invalid_library_bounds(self):
        with self.assertRaises(ValueError):
            classify(1, 3, 2)


if __name__ == "__main__":
    unittest.main()
