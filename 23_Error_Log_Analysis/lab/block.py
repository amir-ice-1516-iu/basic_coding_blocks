"""Summarize bounded JSON Lines events in one pass."""
import json
from collections import Counter
from dataclasses import dataclass
from typing import BinaryIO

KNOWN = frozenset({"sample_ok", "sample_timeout", "sample_failed"})
FIELDS = frozenset({"ts", "event", "source", "attempt"})


@dataclass(frozen=True)
class Summary:
    counts: dict[str, int]
    invalid: int


def _unique_object(pairs):
    obj = {}
    for key, value in pairs:
        if key in obj:
            raise ValueError("duplicate field")
        obj[key] = value
    return obj


def summarize(source: BinaryIO, *, max_line_bytes: int = 4096) -> Summary:
    """Read an ordinary blocking binary file; limit includes newline if present."""
    if type(max_line_bytes) is not int or not 1 <= max_line_bytes <= 1_048_576:
        raise ValueError("max_line_bytes outside supported range")
    counts: Counter[str] = Counter()
    invalid = 0
    while line := source.readline(max_line_bytes + 1):
        if len(line) > max_line_bytes:
            invalid += 1
            # One overlong record is one error, even across multiple chunks.
            while not line.endswith(b"\n"):
                line = source.readline(max_line_bytes + 1)
                if not line:
                    break
            continue
        try:
            record = json.loads(line.decode("utf-8"), object_pairs_hook=_unique_object)
        except (UnicodeError, RecursionError, ValueError):
            invalid += 1
            continue
        if (not isinstance(record, dict) or record.keys() != FIELDS
                or not isinstance(record["event"], str) or record["event"] not in KNOWN
                or not isinstance(record["ts"], str) or not isinstance(record["source"], str)
                or type(record["attempt"]) is not int or not 1 <= record["attempt"] <= 1000):
            invalid += 1
            continue
        counts[record["event"]] += 1
    return Summary(dict(sorted(counts.items())), invalid)


if __name__ == "__main__":
    from io import BytesIO

    source = BytesIO(
        b'{"ts":"2026-01-01T00:00:00Z","event":"sample_timeout","source":"sim","attempt":1}\n'
        b'not JSON\n'
        b'{"ts":"2026-01-01T00:00:10Z","event":"sample_ok","source":"sim","attempt":2}'
    )
    result = summarize(source)
    print(json.dumps({"counts": result.counts, "invalid": result.invalid}, sort_keys=True))
