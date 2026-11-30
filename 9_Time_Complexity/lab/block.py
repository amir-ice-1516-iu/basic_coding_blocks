"""Immutable timestamp index; prepare once, query intervals repeatedly."""
from bisect import bisect_left
from collections.abc import Iterable, Iterator
from dataclasses import dataclass
from itertools import pairwise
from math import isfinite


@dataclass(frozen=True)
class Sample:
    ts_ms: int
    value: float

    def __post_init__(self) -> None:
        _check_timestamp(self.ts_ms)
        if type(self.value) not in (int, float):
            raise ValueError("sample value must be numeric")
        try:
            finite = isfinite(self.value)
        except OverflowError as exc:
            raise ValueError("sample value is too large") from exc
        if not finite:
            raise ValueError("sample value must be finite")


def _check_timestamp(value: int) -> None:
    if type(value) is not int or value < 0:
        raise ValueError("timestamp must be a non-negative integer")


class SampleIndex:
    def __init__(self, records: Iterable[Sample]):
        samples = tuple(sorted(records, key=lambda row: row.ts_ms))
        self._times = tuple(row.ts_ms for row in samples)
        if any(a == b for a, b in pairwise(self._times)):
            raise ValueError("duplicate timestamp; partition or deduplicate before indexing")
        self._samples = samples

    def range(self, start_ms: int, stop_ms: int) -> Iterator[Sample]:
        """Return ascending samples in the half-open interval [start, stop)."""
        _check_timestamp(start_ms)
        _check_timestamp(stop_ms)
        if start_ms > stop_ms:
            raise ValueError("start must not exceed stop")
        left = bisect_left(self._times, start_ms)
        right = bisect_left(self._times, stop_ms, lo=left)
        return (self._samples[i] for i in range(left, right))


def main() -> None:
    index = SampleIndex((Sample(300, 20.4), Sample(100, 18.1), Sample(200, 19.6)))
    print("Window [150, 300):")
    for reading in index.range(150, 300):
        print(f"{reading.ts_ms} ms: {reading.value:.1f}")


if __name__ == "__main__":
    main()
