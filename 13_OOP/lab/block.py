"""Use composition to keep a device policy independent of the transport."""
from dataclasses import dataclass
from typing import Protocol


@dataclass(frozen=True)
class Event:
    sensor: str
    reading: int


class EventSink(Protocol):
    def publish(self, event: Event) -> None:
        """Accept one previously validated reading, or raise an error."""


class ReadingReporter:
    """Filter invalid readings before delegating to a supplied sink."""

    def __init__(self, sink: EventSink, minimum: int, maximum: int) -> None:
        if type(minimum) is not int or type(maximum) is not int or minimum > maximum:
            raise ValueError("expected an ordered integer range")
        self._sink = sink
        self._minimum = minimum
        self._maximum = maximum

    def report(self, sensor: str, reading: int) -> None:
        if not isinstance(sensor, str) or not sensor.strip():
            raise ValueError("sensor name must not be blank")
        if type(reading) is not int or not self._minimum <= reading <= self._maximum:
            raise ValueError("reading is not an integer in the allowed range")
        self._sink.publish(Event(sensor.strip(), reading))


class MemorySink:
    """A local demonstration adapter, not durable storage."""

    def __init__(self) -> None:
        self.events: list[Event] = []

    def publish(self, event: Event) -> None:
        self.events.append(event)


if __name__ == "__main__":
    sink = MemorySink()
    reporter = ReadingReporter(sink, 0, 120)
    reporter.report("pump-1", 42)
    print(f"{sink.events[0].sensor}: {sink.events[0].reading}")
