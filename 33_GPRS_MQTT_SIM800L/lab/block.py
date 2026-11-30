"""Offline connection lifecycle for a cellular MQTT adapter."""
from dataclasses import dataclass, field
from enum import Enum, auto


class Stage(Enum):
    WAIT = auto()
    GPRS = auto()
    MQTT = auto()
    ONLINE = auto()


@dataclass
class Link:
    """One in-flight adapter step at a time; events carry its attempt ID."""
    timeout_ms: int = 5000
    backoff_ms: int = 1000
    max_backoff_ms: int = 30000
    stage: Stage = field(init=False, default=Stage.WAIT)
    due_ms: int = field(init=False, default=0)
    attempt: int = field(init=False, default=0)
    failures: int = field(init=False, default=0)
    _last_ms: int = field(init=False, default=0)

    def __post_init__(self) -> None:
        values = (self.timeout_ms, self.backoff_ms, self.max_backoff_ms)
        if any(type(n) is not int or n <= 0 for n in values) or self.backoff_ms > self.max_backoff_ms:
            raise ValueError("expected positive timeouts and initial backoff at most cap")

    def _advance_time(self, now_ms: int) -> None:
        if type(now_ms) is not int or now_ms < self._last_ms:
            raise ValueError("time must be a nondecreasing integer millisecond counter")
        self._last_ms = now_ms

    def _back_off(self, now_ms: int) -> None:
        self.failures = min(32, self.failures + 1)
        delay = min(self.max_backoff_ms, self.backoff_ms * (1 << (self.failures - 1)))
        self.stage, self.due_ms = Stage.WAIT, now_ms + delay

    def tick(self, now_ms: int) -> tuple[str, ...]:
        """Return adapter actions; call regularly even if there is no I/O."""
        self._advance_time(now_ms)
        if now_ms < self.due_ms:
            return ()
        if self.stage in (Stage.GPRS, Stage.MQTT):
            self._back_off(now_ms)
            return ("close_link",)
        if self.stage == Stage.WAIT:
            self.attempt += 1
            self.stage, self.due_ms = Stage.GPRS, now_ms + self.timeout_ms
            return ("attach_gprs",)
        return ()

    def event(self, now_ms: int, event: str, attempt: int) -> tuple[str, ...]:
        """Handle gprs_ok, mqtt_ok, or failed from the current attempt."""
        self._advance_time(now_ms)
        if event not in ("gprs_ok", "mqtt_ok", "failed"):
            raise ValueError("unknown adapter event")
        if self.stage == Stage.WAIT or attempt != self.attempt:
            return ()
        if self.stage in (Stage.GPRS, Stage.MQTT) and now_ms >= self.due_ms:
            self._back_off(now_ms)
            return ("close_link",)
        if event == "failed":
            self._back_off(now_ms)
            return ("close_link",)
        if event == "gprs_ok" and self.stage == Stage.GPRS:
            self.stage, self.due_ms = Stage.MQTT, now_ms + self.timeout_ms
            return ("connect_mqtt",)
        if event == "mqtt_ok" and self.stage == Stage.MQTT:
            self.stage, self.failures = Stage.ONLINE, 0
            return ("link_ready",)
        return ()


if __name__ == "__main__":
    link = Link()
    print(link.tick(0), link.attempt)
    print(link.event(100, "gprs_ok", link.attempt))
    print(link.event(300, "mqtt_ok", link.attempt))
    print(link.event(400, "failed", link.attempt), "retry at", link.due_ms)
