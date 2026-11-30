"""A telemetry service composed with repository and clock ports."""
from collections.abc import Callable
from dataclasses import dataclass
from datetime import datetime, timezone
from typing import Protocol


@dataclass(frozen=True)
class Observation:
    sensor: str
    value: int
    state: str
    at: datetime


class Repository(Protocol):
    def save(self, observation: Observation) -> None:
        """Persist one observation, or raise an error."""


class Ingest:
    """Use case: classify a validated input and save the immutable result."""

    def __init__(self, repository: Repository, clock: Callable[[], datetime], *,
                 warning_at: int) -> None:
        if type(warning_at) is not int:
            raise ValueError("warning_at must be an integer")
        self._repository = repository
        self._clock = clock
        self._threshold = warning_at

    def record(self, sensor: str, value: int) -> Observation:
        if not isinstance(sensor, str) or not sensor.strip() or type(value) is not int:
            raise ValueError("expected a sensor name and integer value")
        timestamp = self._clock()
        if not isinstance(timestamp, datetime) or timestamp.utcoffset() is None:
            raise ValueError("clock must return an aware timestamp")
        state = "warning" if value >= self._threshold else "normal"
        event = Observation(sensor.strip(), value, state, timestamp.astimezone(timezone.utc))
        self._repository.save(event)
        return event


class MemoryRepository:
    """In-memory teaching adapter, deliberately not persistent."""

    def __init__(self) -> None:
        self.observations: list[Observation] = []

    def save(self, observation: Observation) -> None:
        self.observations.append(observation)


if __name__ == "__main__":
    repository = MemoryRepository()
    use_case = Ingest(repository, lambda: datetime(2026, 1, 1, tzinfo=timezone.utc),
                      warning_at=80)
    result = use_case.record("pump-1", 85)
    print(f"{result.sensor}: {result.state} at {result.at.isoformat()}")
