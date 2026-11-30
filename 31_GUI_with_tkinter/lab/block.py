"""Validation at a GUI boundary, without depending on a display."""
from dataclasses import dataclass
from decimal import Decimal, InvalidOperation
import re


@dataclass(frozen=True)
class Limits:
    low: Decimal
    high: Decimal


def parse_limits(low: str, high: str) -> Limits:
    """Parse a decimal Celsius range; reject invalid fields before commit."""
    def parse(raw: str, field: str) -> Decimal:
        text = raw.strip()
        if len(text) > 16 or not re.fullmatch(r"[+-]?[0-9]+(?:\.[0-9]{1,2})?", text):
            raise ValueError(f"{field}: enter a decimal with up to two decimal places")
        try:
            value = Decimal(text)
        except InvalidOperation as error:
            raise ValueError(f"{field}: invalid decimal") from error
        if not Decimal("-50") <= value <= Decimal("150"):
            raise ValueError(f"{field}: keep the value between -50 and 150 C")
        return value

    start, end = parse(low, "Low"), parse(high, "High")
    if start >= end:
        raise ValueError("Low must be below high")
    return Limits(start, end)


if __name__ == "__main__":
    limits = parse_limits("2.00", "8.00")
    print(f"Accepted: {limits.low} to {limits.high} C")
