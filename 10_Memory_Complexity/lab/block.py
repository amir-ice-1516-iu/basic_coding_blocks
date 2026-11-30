"""Fixed-window statistics for a potentially unbounded input stream."""
from collections import deque
from collections.abc import Iterable, Iterator
from dataclasses import dataclass


@dataclass(frozen=True)
class Summary:
    count: int
    total: int

    @property
    def mean(self) -> float:
        return self.total / self.count


def rolling_summary(samples: Iterable[int], width: int) -> Iterator[Summary]:
    """Return one summary per input; include warm-up samples in counts."""
    if type(width) is not int or not 1 <= width <= 1_000_000:
        raise ValueError("width must be 1 through 1,000,000")
    window: deque[int] = deque()
    total = 0
    for value in samples:
        if type(value) is not int or not -(1 << 31) <= value < 1 << 31:
            raise ValueError("sample must be a signed 32-bit integer")
        if len(window) == width:
            total -= window.popleft()
        window.append(value)
        total += value
        yield Summary(len(window), total)


def main() -> None:
    for view in rolling_summary(iter((1000, 1100, 1200, 900, 1300)), width=3):
        print(f"n={view.count} mean={view.mean:.1f}")


if __name__ == "__main__":
    main()
