"""Merge overlapping downtime intervals before summing elapsed time."""

from collections.abc import Iterable

Interval = tuple[int, int]


def merge_intervals(intervals: Iterable[Interval]) -> list[Interval]:
    """Merge half-open [start, end) intervals expressed in nonnegative ticks."""
    valid: list[Interval] = []
    for start, end in intervals:
        if type(start) is not int or type(end) is not int or not 0 <= start <= end:
            raise ValueError("expected nonnegative integer timestamps with start <= end")
        if start < end:
            valid.append((start, end))
    valid.sort()
    combined: list[Interval] = []
    for start, end in valid:
        if combined and start <= combined[-1][1]:
            old_start, old_end = combined[-1]
            combined[-1] = (old_start, max(old_end, end))
        else:
            combined.append((start, end))
    return combined


def downtime(intervals: Iterable[Interval]) -> int:
    """Return total union length in the input clock's units."""
    return sum(end - start for start, end in merge_intervals(intervals))


def main() -> None:
    faults = [(25, 35), (10, 20), (15, 28), (40, 42)]
    print(f"Merged intervals: {merge_intervals(faults)}")
    print(f"Downtime: {downtime(faults)} ticks")


if __name__ == "__main__":
    main()
