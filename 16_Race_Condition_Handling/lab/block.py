"""Protect an inventory check and update as one operation."""
from threading import Lock


class Stock:
    """In-process reservation counter. Initialize once and share by reference."""

    def __init__(self, available: int) -> None:
        if type(available) is not int or available < 0:
            raise ValueError("available must be a nonnegative integer")
        self._available = available
        self._lock = Lock()

    @property
    def remaining(self) -> int:
        with self._lock:
            return self._available

    def reserve(self, units: int) -> bool:
        """Atomically subtract units only if enough are available."""
        if type(units) is not int or units < 1:
            raise ValueError("units must be a positive integer")
        with self._lock:
            if units > self._available:
                return False
            self._available -= units
            return True


if __name__ == "__main__":
    from concurrent.futures import ThreadPoolExecutor

    stock = Stock(2)
    with ThreadPoolExecutor(max_workers=4) as pool:
        accepted = sum(pool.map(stock.reserve, (1, 1, 1, 1)))
    print(f"accepted={accepted} remaining={stock.remaining}")
