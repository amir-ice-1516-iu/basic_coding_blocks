"""Decode one bounded, versioned telemetry record before passing it downstream."""
import json
import math
from dataclasses import dataclass

MAX_BYTES = 4096
FIELDS = frozenset({"v", "device", "seq", "value"})


@dataclass(frozen=True)
class Reading:
    device: str
    seq: int
    value: float


def _unique_pairs(pairs):
    result = {}
    for name, value in pairs:
        if name in result:
            raise ValueError("duplicate JSON key")
        result[name] = value
    return result


def decode_reading(payload: bytes) -> Reading:
    """Accept a UTF-8 version-1 object; raise ValueError on bad input."""
    if len(payload) > MAX_BYTES:
        raise ValueError("reading exceeds byte limit")
    try:
        record = json.loads(payload.decode("utf-8"), object_pairs_hook=_unique_pairs)
    except (UnicodeError, RecursionError, ValueError) as error:
        raise ValueError("invalid JSON reading") from error
    if type(record) is not dict or record.keys() != FIELDS:
        raise ValueError("unexpected JSON fields")
    if type(record["v"]) is not int or record["v"] != 1:
        raise ValueError("unsupported schema version")
    device = record["device"]
    if (not isinstance(device, str) or not 1 <= len(device) <= 32
            or not device.isascii()
            or not all(c.isalnum() or c in "-_" for c in device)):
        raise ValueError("invalid device ID")
    seq = record["seq"]
    if type(seq) is not int or not 0 <= seq <= 2**32 - 1:
        raise ValueError("invalid sequence number")
    value = record["value"]
    if type(value) not in (int, float) or not -1e9 <= value <= 1e9:
        raise ValueError("invalid reading")
    numeric = float(value)
    if not math.isfinite(numeric):
        raise ValueError("reading must be finite")
    return Reading(device, seq, numeric)


if __name__ == "__main__":
    result = decode_reading(b'{"v":1,"device":"meter-17","seq":42,"value":12.5}')
    print(f"{result.device} #{result.seq}: {result.value}")
