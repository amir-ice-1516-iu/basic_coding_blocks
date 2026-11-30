"""Versioned password storage for an authorized service, using scrypt."""

import hashlib
import hmac
import re
import secrets

_VERSION = "scrypt-v1"
_SALT_BYTES = 16
_DIGEST_BYTES = 32
_MAX_PASSWORD_BYTES = 1024
# Fixed parameters prevent a stored record from choosing resource costs.
_N, _R, _P, _MAXMEM = 2**15, 8, 3, 64 * 1024**2
_RECORD = re.compile(
    rf"{_VERSION}\$([0-9a-f]{{{_SALT_BYTES * 2}}})\$([0-9a-f]{{{_DIGEST_BYTES * 2}}})"
)


def _validate(password: bytes) -> None:
    if type(password) is not bytes or not 1 <= len(password) <= _MAX_PASSWORD_BYTES:
        raise ValueError("password must be 1–1024 bytes")


def _derive(password: bytes, salt: bytes) -> bytes:
    return hashlib.scrypt(
        password, salt=salt, n=_N, r=_R, p=_P,
        maxmem=_MAXMEM, dklen=_DIGEST_BYTES,
    )


def create_record(password: bytes) -> str:
    """Generate a fresh random salt and return a storage record, never plaintext."""
    _validate(password)
    salt = secrets.token_bytes(_SALT_BYTES)
    digest = _derive(password, salt)
    return f"{_VERSION}${salt.hex()}${digest.hex()}"


def verify_password(password: bytes, record: str) -> bool:
    """Return False on invalid inputs/mismatch; KDF runtime failures propagate."""
    if type(record) is not str or len(record) != len(_VERSION) + 2 + 96:
        return False
    fields = _RECORD.fullmatch(record)
    if fields is None:
        return False
    try:
        _validate(password)
    except ValueError:
        return False
    salt, expected = (bytes.fromhex(field) for field in fields.groups())
    return hmac.compare_digest(_derive(password, salt), expected)


def main() -> None:
    record = create_record(b"fictional-demo-only")
    print(f"Correct input: {verify_password(b'fictional-demo-only', record)}")
    print(f"Different input: {verify_password(b'not-the-same', record)}")


if __name__ == "__main__":
    main()
