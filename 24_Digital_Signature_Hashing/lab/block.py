"""Streaming SHA-256 and shared-key HMAC-SHA-256 verification."""
import hashlib
import hmac
import re
from typing import BinaryIO

_CHUNK = 64 * 1024
_DOMAIN = b"basic-coding-blocks:telemetry:v1\x00"
_HEX = re.compile(r"[0-9a-fA-F]{64}", re.ASCII)


def sha256_hex(source: BinaryIO) -> str:
    """Hash a blocking binary stream from its current position to EOF."""
    digest = hashlib.sha256()
    while chunk := source.read(_CHUNK):
        digest.update(chunk)
    return digest.hexdigest()


def _mac(key: bytes, payload: bytes) -> hmac.HMAC:
    if not isinstance(key, bytes) or len(key) < 32:
        raise ValueError("use at least 32 random bytes for this shared key")
    tag = hmac.new(key, digestmod="sha256")
    tag.update(_DOMAIN)
    tag.update(payload)
    return tag


def tag_hex(key: bytes, payload: bytes) -> str:
    """Authenticate exact bytes within this example's protocol domain."""
    return _mac(key, payload).hexdigest()


def tag_matches(key: bytes, payload: bytes, expected_hex: str) -> bool:
    """Reject malformed tags; use constant-time comparison for valid tags."""
    if not isinstance(expected_hex, str) or not _HEX.fullmatch(expected_hex):
        return False
    return hmac.compare_digest(_mac(key, payload).digest(), bytes.fromhex(expected_hex))


if __name__ == "__main__":
    from io import BytesIO

    message = b"abc"
    # Public test fixture, not a usable secret.
    example_key = b"demo-only-key".ljust(32, b"!")
    expected = tag_hex(example_key, message)
    print(f"sha256: {sha256_hex(BytesIO(message))}")
    print(f"valid tag: {tag_matches(example_key, message, expected)}")
    print(f"tampered: {tag_matches(example_key, b'abd', expected)}")
