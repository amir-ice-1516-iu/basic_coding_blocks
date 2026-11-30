"""Pure bit-field operations for an unsigned register snapshot, not MMIO."""
from dataclasses import dataclass

WORD_BITS = 16
WORD_MASK = (1 << WORD_BITS) - 1


@dataclass(frozen=True)
class Field:
    shift: int
    width: int

    def __post_init__(self) -> None:
        if (type(self.shift) is not int or type(self.width) is not int
                or not 0 <= self.shift < WORD_BITS
                or not 1 <= self.width <= WORD_BITS - self.shift):
            raise ValueError("field must fit inside a 16-bit word")

    @property
    def value_mask(self) -> int:
        return (1 << self.width) - 1

    @property
    def mask(self) -> int:
        return self.value_mask << self.shift


def _require_uint(value: int, maximum: int, label: str) -> None:
    if type(value) is not int or not 0 <= value <= maximum:
        raise ValueError(f"{label} must be an integer in [0, {maximum}]")


def extract(word: int, field: Field) -> int:
    """Read a field at bit zero; validate the width of the input snapshot."""
    _require_uint(word, WORD_MASK, "word")
    return (word >> field.shift) & field.value_mask


def insert(word: int, field: Field, value: int) -> int:
    """Replace a field without changing any bit outside its mask."""
    _require_uint(word, WORD_MASK, "word")
    _require_uint(value, field.value_mask, "value")
    return (word & ~field.mask) | (value << field.shift)


def main() -> None:
    rate = Field(4, 3)
    before = 0xA50F
    after = insert(before, rate, 5)
    print(f"Snapshot: 0x{before:04X} -> 0x{after:04X}")
    print(f"Decoded rate: {extract(after, rate)}")


if __name__ == "__main__":
    main()
