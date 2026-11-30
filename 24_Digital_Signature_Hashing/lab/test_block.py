import hashlib
import io
import unittest

from block import sha256_hex, tag_hex, tag_matches


class VerificationTests(unittest.TestCase):
    def test_hash_matches_published_abc_vector_and_chunked_full_data(self):
        self.assertEqual(
            sha256_hex(io.BytesIO(b"abc")),
            "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
        )
        data = b"1234" * 49152
        source = io.BytesIO(data)
        source.seek(4)
        self.assertEqual(sha256_hex(source), hashlib.sha256(data[4:]).hexdigest())

    def test_authenticity_detects_payload_key_and_tag_changes(self):
        key = b"T" * 32
        tag = tag_hex(key, b"reading=10")
        self.assertTrue(tag_matches(key, b"reading=10", tag.upper()))
        self.assertFalse(tag_matches(key, b"reading=11", tag))
        self.assertFalse(tag_matches(b"X" * 32, b"reading=10", tag))
        other = "0" if tag[-1] != "0" else "1"
        self.assertFalse(tag_matches(key, b"reading=10", tag[:-1] + other))

    def test_invalid_config_and_malformed_hex(self):
        with self.assertRaises(ValueError):
            tag_hex(b"short", b"payload")
        for tag in ("", "z" * 64, "a" * 63 + "\n", "a" * 65, b"a" * 64):
            self.assertFalse(tag_matches(b"T" * 32, b"payload", tag))
