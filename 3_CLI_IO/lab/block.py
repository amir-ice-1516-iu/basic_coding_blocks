"""Argument parsing and stable exit codes for a sensor threshold check."""

import argparse
from collections.abc import Sequence
import sys


def whole_number(text: str) -> int:
    """Keep operator input bounded, decimal, and free of implicit syntax."""
    digits = text.removeprefix("-")
    if not (1 <= len(digits) <= 6 and digits.isascii() and digits.isdecimal()):
        raise argparse.ArgumentTypeError("expected a decimal integer of at most 6 digits")
    return int(text, 10)


def classify(reading: int, minimum: int, maximum: int) -> str:
    if minimum > maximum:
        raise ValueError("min must not exceed max")
    if reading < minimum:
        return "LOW"
    if reading > maximum:
        return "HIGH"
    return "OK"


def main(argv: Sequence[str] | None = None) -> int:
    """Return 0 for in range and 1 for an alert; argparse uses 2 for errors."""
    parser = argparse.ArgumentParser(
        description="Check a sensor reading against inclusive alarm limits.",
        allow_abbrev=False,
    )
    parser.add_argument("reading", type=whole_number)
    parser.add_argument("--min", dest="minimum", type=whole_number, default=10)
    parser.add_argument("--max", dest="maximum", type=whole_number, default=30)
    values = parser.parse_args(argv)
    if values.minimum > values.maximum:
        parser.error("--min cannot exceed --max")
    state = classify(values.reading, values.minimum, values.maximum)
    print(state)
    return 0 if state == "OK" else 1


if __name__ == "__main__":
    # No-argument execution teaches the interface with an inline example.
    raise SystemExit(main(sys.argv[1:] or ["20"]))
