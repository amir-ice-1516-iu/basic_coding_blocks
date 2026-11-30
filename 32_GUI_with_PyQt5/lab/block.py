"""Pure presentation logic for a bounded read-only telemetry table."""
from dataclasses import dataclass
from math import isfinite
from typing import Iterable


@dataclass(frozen=True)
class Reading:
    sensor: str
    value: float | None
    alarm: bool = False


def table_rows(readings: Iterable[Reading], *, maximum: int = 128
               ) -> tuple[tuple[str, str, str], ...]:
    """Return bounded, stable display data without consuming unbounded input."""
    if type(maximum) is not int or not 1 <= maximum <= 4096:
        raise ValueError("maximum must be between 1 and 4096")
    rows = []
    seen: set[str] = set()
    for reading in readings:
        if len(rows) == maximum:
            raise ValueError("too many readings")
        name = reading.sensor
        if (not isinstance(name, str) or not 1 <= len(name) <= 48
                or not name.isprintable() or name in seen):
            raise ValueError("invalid or duplicate sensor name")
        seen.add(name)
        if reading.value is None:
            value, status = "—", "No data"
        else:
            if not isfinite(reading.value):
                raise ValueError("non-finite reading")
            value = f"{reading.value:.2f}"
            status = "Alarm" if reading.alarm else "OK"
        rows.append((name, value, status))
    return tuple(sorted(rows, key=lambda row: row[0]))


if __name__ == "__main__":
    for row in table_rows([Reading("pump-B", None), Reading("pump-A", 18.5, True)]):
        print(" | ".join(row))
