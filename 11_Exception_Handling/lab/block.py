"""Typed configuration failures at the filesystem/parse trust boundary."""
from dataclasses import dataclass
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

MAX_BYTES = 4096
_IDENTIFIER = re.compile(r"[A-Za-z0-9][A-Za-z0-9_-]{0,31}")


class ConfigError(Exception):
    """Base class consumers can catch at the top level."""


class ConfigAccessError(ConfigError):
    """The filesystem did not supply a readable file."""


class InvalidConfigError(ConfigError):
    """Bytes were read, but the settings are invalid."""


@dataclass(frozen=True)
class Settings:
    device_id: str
    period_ms: int


def _unique_fields(pairs: list[tuple[str, object]]) -> dict[str, object]:
    result: dict[str, object] = {}
    for key, value in pairs:
        if key in result:
            raise InvalidConfigError("duplicate configuration field")
        result[key] = value
    return result


def read_settings(path: Path) -> Settings:
    """Read a bounded UTF-8 JSON document; classify only expected failures."""
    try:
        with path.open("rb") as stream:
            data = stream.read(MAX_BYTES + 1)
    except OSError as exc:
        raise ConfigAccessError("cannot read settings file") from exc
    if len(data) > MAX_BYTES:
        raise InvalidConfigError("settings file exceeds the byte limit")
    try:
        decoded = json.loads(data.decode("utf-8"), object_pairs_hook=_unique_fields)
    except (ValueError, RecursionError) as exc:
        # ValueError also covers Python's integer conversion length guard.
        raise InvalidConfigError("settings must be a valid UTF-8 JSON document") from exc
    if not isinstance(decoded, dict) or decoded.keys() != {"device_id", "period_ms"}:
        raise InvalidConfigError("expected only device_id and period_ms")
    device_id, period = decoded["device_id"], decoded["period_ms"]
    if not isinstance(device_id, str) or _IDENTIFIER.fullmatch(device_id) is None:
        raise InvalidConfigError("device_id has an invalid format")
    if type(period) is not int or not 50 <= period <= 60_000:
        raise InvalidConfigError("period_ms must be an integer between 50 and 60000")
    return Settings(device_id, period)


def main() -> None:
    with TemporaryDirectory() as workspace:
        path = Path(workspace) / "demo.json"
        path.write_text('{"device_id":"meter-1","period_ms":1000}', encoding="utf-8")
        settings = read_settings(path)
        print(f"{settings.device_id}: poll every {settings.period_ms} ms")
        path.write_text('{"device_id":"meter-1","period_ms":true}', encoding="utf-8")
        try:
            read_settings(path)
        except InvalidConfigError as exc:
            print(f"Rejected: {exc}")


if __name__ == "__main__":
    main()
