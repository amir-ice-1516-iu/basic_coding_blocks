"""Emit one structured, secret-safe JSON line per allowlisted event."""
import json
import logging
import re
from datetime import datetime, timezone

EVENTS = {
    "sample_ok": logging.INFO,
    "sample_timeout": logging.WARNING,
    "sample_failed": logging.ERROR,
}
_ID = re.compile(r"[a-zA-Z0-9_-]{1,32}", re.ASCII)


def emit_event(logger: logging.Logger, event: str, source: str, *,
               attempt: int, at: datetime | None = None) -> None:
    """Log a validated event; use synthetic, non-secret source IDs."""
    if event not in EVENTS:
        raise ValueError("unknown event code")
    if not isinstance(source, str) or not _ID.fullmatch(source):
        raise ValueError("invalid source ID")
    if type(attempt) is not int or not 1 <= attempt <= 1000:
        raise ValueError("invalid attempt")
    when = datetime.now(timezone.utc) if at is None else at
    if when.tzinfo is None or when.utcoffset() is None:
        raise ValueError("timestamp must have a time zone")
    line = json.dumps({
        "ts": when.astimezone(timezone.utc).isoformat(timespec="seconds")
                  .replace("+00:00", "Z"),
        "event": event,
        "source": source,
        "attempt": attempt,
    }, separators=(",", ":"), ensure_ascii=True)
    logger.log(EVENTS[event], "%s", line)


if __name__ == "__main__":
    import sys

    logger = logging.getLogger("telemetry_demo")
    logger.propagate = False
    handler = logging.StreamHandler(sys.stdout)
    handler.setFormatter(logging.Formatter("%(message)s"))
    logger.addHandler(handler)
    emit_event(logger, "sample_timeout", "meter_sim", attempt=2,
               at=datetime(2026, 1, 1, tzinfo=timezone.utc))
