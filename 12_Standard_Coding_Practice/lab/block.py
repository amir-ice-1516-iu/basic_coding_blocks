"""Separate a pure device decision from its explicitly injected action."""
from collections.abc import Callable
from dataclasses import dataclass
from enum import Enum


class Verdict(Enum):
    NO_ACTION = "no-action"
    REVIEW = "review"
    ALERT = "alert"


@dataclass(frozen=True)
class Policy:
    max_data_age_ms: int
    high_milli_c: int

    def __post_init__(self) -> None:
        if type(self.max_data_age_ms) is not int or self.max_data_age_ms <= 0:
            raise ValueError("maximum data age must be a positive integer")
        if type(self.high_milli_c) is not int or not -100_000 <= self.high_milli_c <= 300_000:
            raise ValueError("high limit must be integer milli-Celsius in sensor range")


@dataclass(frozen=True)
class Reading:
    age_ms: int
    milli_c: int

    def __post_init__(self) -> None:
        if type(self.age_ms) is not int or self.age_ms < 0:
            raise ValueError("reading age must be a non-negative integer")
        if type(self.milli_c) is not int or not -100_000 <= self.milli_c <= 300_000:
            raise ValueError("reading outside sensor range")


def evaluate(reading: Reading, policy: Policy) -> Verdict:
    """Never classify stale measurements as a current temperature alarm."""
    if reading.age_ms > policy.max_data_age_ms:
        return Verdict.REVIEW
    if reading.milli_c >= policy.high_milli_c:
        return Verdict.ALERT
    return Verdict.NO_ACTION


def evaluate_and_report(reading: Reading, policy: Policy, *,
                        emit: Callable[[Verdict], None]) -> Verdict:
    """Emit actionable verdicts; transport failure propagates to caller."""
    verdict = evaluate(reading, policy)
    if verdict is not Verdict.NO_ACTION:
        emit(verdict)
    return verdict


def main() -> None:
    policy = Policy(max_data_age_ms=500, high_milli_c=70_000)
    for reading in (Reading(100, 65_000), Reading(100, 70_000), Reading(501, 71_000)):
        print(evaluate_and_report(reading, policy, emit=lambda _: None).value)


if __name__ == "__main__":
    main()
