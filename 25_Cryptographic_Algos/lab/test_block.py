import unittest
from unittest.mock import patch

from block import create_record, verify_password


class PasswordStorageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.record = create_record(b"synthetic-only")

    def test_correct_and_wrong(self):
        self.assertTrue(verify_password(b"synthetic-only", self.record))
        self.assertFalse(verify_password(b"not-it", self.record))

    def test_repeat_uses_new_salt(self):
        self.assertNotEqual(
            self.record.split("$")[1],
            create_record(b"synthetic-only").split("$")[1],
        )

    def test_invalid_record_never_derives(self):
        with patch("block._derive") as derive:
            for bogus in (
                "", self.record.replace("v1", "v2"),
                self.record[:-1] + "z", self.record + "0" * 4096,
            ):
                self.assertFalse(verify_password(b"synthetic-only", bogus))
            derive.assert_not_called()

    def test_invalid_passwords(self):
        for value in (b"", b"x" * 1025, "not bytes"):
            with self.subTest(value=type(value)), self.assertRaises(ValueError):
                create_record(value)
            self.assertFalse(verify_password(value, self.record))

    def test_runtime_error_not_a_mismatch(self):
        with patch("block._derive", side_effect=RuntimeError("unavailable")):
            with self.assertRaises(RuntimeError):
                verify_password(b"synthetic-only", self.record)


if __name__ == "__main__":
    unittest.main()
