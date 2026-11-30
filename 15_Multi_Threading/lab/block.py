"""Bound submission to a thread pool and consume results in input order."""
from collections import deque
from collections.abc import Callable, Iterable, Iterator
from concurrent.futures import Future, ThreadPoolExecutor
from typing import TypeVar

T = TypeVar("T")
R = TypeVar("R")


def bounded_map(task: Callable[[T], R], items: Iterable[T], *,
                workers: int = 4, max_in_flight: int = 8) -> Iterator[R]:
    """Submit at most max_in_flight jobs, yielding results in input order.

    Close the iterator if stopping early. Running tasks are joined on close;
    give blocking operations their own timeouts.
    """
    if type(workers) is not int or type(max_in_flight) is not int:
        raise ValueError("limits must be integers")
    if workers < 1 or max_in_flight < 1:
        raise ValueError("limits must be positive")
    source = iter(items)
    pending: deque[Future[R]] = deque()
    pool = ThreadPoolExecutor(max_workers=workers)
    finished_source = False
    try:
        while True:
            while len(pending) < max_in_flight and not finished_source:
                try:
                    item = next(source)
                except StopIteration:
                    finished_source = True
                else:
                    pending.append(pool.submit(task, item))
            if not pending:
                return
            yield pending.popleft().result()
    finally:
        # Future.cancel is best effort; already-running jobs must finish.
        pool.shutdown(wait=True, cancel_futures=True)


if __name__ == "__main__":
    def decode(text: str) -> int:
        return int(text, 16)

    print(list(bounded_map(decode, ["0a", "0f", "14"], workers=2, max_in_flight=2)))
