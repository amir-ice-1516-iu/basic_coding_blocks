from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from block import load_bytes, save_bytes


class SnapshotTests(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = Path(folder.name) / "checkpoint"

    def test_create_replace_and_empty(self):
        save_bytes(self.path, b"old-contents")
        save_bytes(self.path, b"new")
        self.assertEqual(load_bytes(self.path, max_bytes=3), b"new")
        save_bytes(self.path, b"")
        self.assertEqual(load_bytes(self.path, max_bytes=0), b"")

    def test_bounded_read_and_invalid_limits(self):
        save_bytes(self.path, b"12345")
        with self.assertRaisesRegex(ValueError, "exceeds"):
            load_bytes(self.path, max_bytes=4)
        with self.assertRaisesRegex(ValueError, "nonnegative"):
            load_bytes(self.path, max_bytes=-1)

    def test_missing_file_visible(self):
        with self.assertRaises(FileNotFoundError):
            load_bytes(self.path, max_bytes=12)

    def test_failed_sync_leaves_old_bytes_and_no_temporary_file(self):
        save_bytes(self.path, b"old")
        with patch("block.os.fsync", side_effect=OSError("simulated failure")):
            with self.assertRaisesRegex(OSError, "simulated"):
                save_bytes(self.path, b"new")
        self.assertEqual(self.path.read_bytes(), b"old")
        self.assertEqual(list(self.path.parent.iterdir()), [self.path])


if __name__ == "__main__":
    unittest.main()
