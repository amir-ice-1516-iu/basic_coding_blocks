"""Bounded, monotonic event breadcrumbs with no free-form secret payloads."""
from collections import deque
from collections.abc import Callable
from dataclasses import dataclass
from enum import Enum
import time


class Event(Enum):
    START = "start"
    SAMPLE_OK = "sample-ok"
    LINK_DOWN = "link-down"
    TIMEOUT = "timeout"
    RECOVERED = "recovered"


@dataclass(frozen=True)
class Breadcrumb:
    seq: int
    offset_ns: int
    event: Event


class FlightRecorder:
    """One-owner recorder: retain the newest N entries and count overwrites."""

    def __init__(self, capacity: int, clock_ns: Callable[[], int] = time.monotonic_ns):
        if type(capacity) is not int or capacity < 1:
            raise ValueError("capacity must be a positive integer")
        self._events: deque[Breadcrumb] = deque(maxlen=capacity)
        self._clock = clock_ns
        self._origin = self._last = clock_ns()
        self._seq = 0
        self._discarded = 0

    @property
    def discarded(self) -> int:
        return self._discarded

    def record(self, event: Event) -> Breadcrumb:
        if not isinstance(event, Event):
            raise ValueError("record predefined Event codes only")
        now = self._clock()
        if now < self._last:
            raise ValueError("clock must be non-decreasing")
        item = Breadcrumb(self._seq, now - self._origin, event)
        if len(self._events) == self._events.maxlen:
            self._discarded += 1
        self._events.append(item)
        self._last = now
        self._seq += 1
        return item

    def snapshot(self) -> tuple[Breadcrumb, ...]:
        """Return detached immutable state for a report, oldest first."""
        return tuple(self._events)


def main() -> None:
    samples = iter((100, 100, 110, 120, 130))
    trace = FlightRecorder(3, samples.__next__)
    for event in (Event.START, Event.LINK_DOWN, Event.TIMEOUT, Event.RECOVERED):
        trace.record(event)
    for entry in trace.snapshot():
        print(f"#{entry.seq} +{entry.offset_ns} ns {entry.event.value}")
    print(f"Earlier events overwritten: {trace.discarded}")


if __name__ == "__main__":
    main()
