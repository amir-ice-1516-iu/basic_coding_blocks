"""Bounded retries for explicitly transient, safe-to-repeat operations."""
import math
import time
from collections.abc import Callable
from typing import TypeVar

T = TypeVar("T")


def retry(operation: Callable[[], T], *,
          retry_on: tuple[type[Exception], ...], attempts: int = 3,
          initial_delay: float = 0.25, max_delay: float = 2.0,
          sleep: Callable[[float], None] = time.sleep) -> T:
    """Back off between attempts and re-raise the final exception unchanged.

    Set a timeout on each operation separately. Do not retry non-idempotent
    writes unless their API provides a deduplication mechanism.
    """
    if type(attempts) is not int or attempts < 1:
        raise ValueError("attempts must be a positive integer")
    if (not math.isfinite(initial_delay) or not math.isfinite(max_delay)
            or not 0 <= initial_delay <= max_delay):
        raise ValueError("delays must be finite and 0 <= initial_delay <= max_delay")
    if not retry_on or any(not isinstance(t, type) or not issubclass(t, Exception)
                          for t in retry_on):
        raise ValueError("retry_on must contain Exception subclasses")
    delay = initial_delay
    for attempt in range(1, attempts + 1):
        try:
            return operation()
        except retry_on:
            if attempt == attempts:
                raise
        sleep(delay)
        delay = min(max_delay, delay * 2)
    raise AssertionError("unreachable")
