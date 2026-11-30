from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from block import ConfigAccessError, InvalidConfigError, MAX_BYTES, Settings, read_settings


class SettingsTests(unittest.TestCase):
    def setUp(self):
        directory = TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.path = Path(directory.name) / "fixture.json"

    def test_success_and_upper_boundary(self):
        self.path.write_bytes(b'{"device_id":"METER_7","period_ms":60000}')
        self.assertEqual(read_settings(self.path), Settings("METER_7", 60000))

    def test_missing_file_is_not_invalid_json(self):
        with self.assertRaises(ConfigAccessError) as captured:
            read_settings(self.path)
        self.assertIsInstance(captured.exception.__cause__, FileNotFoundError)

    def test_schema_and_input_failures(self):
        fixtures = (
            b"\xff", b"{", b"[]", b" " * (MAX_BYTES + 1),
            b'{"device_id":"ok","period_ms":true}',
            b'{"device_id":"ok","period_ms":49}',
            b'{"device_id":"ok","period_ms":60001}',
            b'{"device_id":"bad id","period_ms":50}',
            b'{"device_id":"ok","period_ms":50,"extra":null}',
            b'{"device_id":"a","device_id":"b","period_ms":50}',
        )
        for data in fixtures:
            with self.subTest(data=data[:40]), self.assertRaises(InvalidConfigError):
                self.path.write_bytes(data)
                read_settings(self.path)

    def test_programmer_error_is_not_swallowed(self):
        with self.assertRaises(AttributeError):
            read_settings(None)
