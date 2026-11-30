"""A pure telemetry presenter, decoupled from Kivy and from any device."""

from dataclasses import dataclass
from math import isfinite


@dataclass(frozen=True)
class ViewState:
    alarm: bool
    status: str
    error: str = ""


def present_temperature(
    raw: str, prior: ViewState, *, clear_below: float = 75, trip_at: float = 80,
) -> ViewState:
    """Validate text and apply hysteresis; invalid readings do not clear alarms."""
    if not (isfinite(clear_below) and isfinite(trip_at) and clear_below < trip_at):
        raise ValueError("require finite clear_below < trip_at")
    if not isinstance(raw, str) or not 1 <= len(raw) <= 64:
        return ViewState(prior.alarm, prior.status, "Enter a numeric temperature.")
    try:
        temperature = float(raw.strip())
    except ValueError:
        return ViewState(prior.alarm, prior.status, "Enter a numeric temperature.")
    if not isfinite(temperature) or not -100 <= temperature <= 250:
        return ViewState(prior.alarm, prior.status, "Temperature is outside the demo range.")
    alarm = temperature >= trip_at or (prior.alarm and temperature >= clear_below)
    return ViewState(alarm, f"{temperature:.1f} °C | {'ALARM' if alarm else 'Normal'}")


def main() -> None:
    state = ViewState(False, "No data")
    for raw in ("72", "81", "77", "74"):
        state = present_temperature(raw, state)
        print(state.status)


if __name__ == "__main__":
    main()
