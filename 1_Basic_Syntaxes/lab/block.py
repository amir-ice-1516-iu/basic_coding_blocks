"""Parse an untyped configuration into a small, typed runtime contract."""

from collections.abc import Mapping
from dataclasses import dataclass


@dataclass(frozen=True, slots=True)
class PollConfig:
    """Validated settings for a local telemetry polling loop."""

    period_ms: int
    batch_size: int
    enabled: bool


def _bounded_int(raw: object, field: str, lower: int, upper: int) -> int:
    if type(raw) is not int or not lower <= raw <= upper:
        raise ValueError(f"{field} must be an integer from {lower} to {upper}")
    return raw


def parse_config(raw: Mapping[str, object]) -> PollConfig:
    """Convert decoded settings; reject typos and implicit type coercion."""
    if not isinstance(raw, Mapping) or any(not isinstance(key, str) for key in raw):
        raise ValueError("configuration must be a mapping with string keys")
    unknown = set(raw).difference({"period_ms", "batch_size", "enabled"})
    if unknown:
        raise ValueError("unknown settings: " + ", ".join(sorted(unknown)))
    if "period_ms" not in raw:
        raise ValueError("period_ms is required")

    period = _bounded_int(raw["period_ms"], "period_ms", 10, 60_000)
    batch = _bounded_int(raw.get("batch_size", 8), "batch_size", 1, 256)
    enabled = raw.get("enabled", True)
    if type(enabled) is not bool:
        raise ValueError("enabled must be true or false")
    return PollConfig(period, batch, enabled)


def main() -> None:
    settings = parse_config({"period_ms": 250, "enabled": True})
    print(f"Poll every {settings.period_ms} ms; batch size {settings.batch_size}")


if __name__ == "__main__":
    main()
