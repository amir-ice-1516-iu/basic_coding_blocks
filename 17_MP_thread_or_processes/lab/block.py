"""Choose threads or spawned processes without changing the job's interface."""
from collections.abc import Callable, Sequence
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from multiprocessing import get_context
from typing import Literal, TypeVar

T = TypeVar("T")
R = TypeVar("R")
Backend = Literal["thread", "process"]


def run_batch(task: Callable[[T], R], items: Sequence[T], *,
              backend: Backend, workers: int = 2) -> list[R]:
    """Execute a small finite batch and preserve input order in the results.

    In process mode, submit module-level functions and picklable inputs and
    outputs. Keep the caller's startup under a main guard.
    """
    if type(workers) is not int or workers < 1:
        raise ValueError("workers must be a positive integer")
    if backend not in ("thread", "process"):
        raise ValueError("backend must be 'thread' or 'process'")
    if not items:
        return []
    if backend == "process":
        pool = ProcessPoolExecutor(max_workers=workers, mp_context=get_context("spawn"))
    else:
        pool = ThreadPoolExecutor(max_workers=workers)
    with pool:
        return list(pool.map(task, items))


def sample_score(sample_size: int) -> int:
    """Example pure-Python CPU job; work grows with sample_size."""
    if type(sample_size) is not int or sample_size < 0:
        raise ValueError("sample_size must be a nonnegative integer")
    return sum(i * i for i in range(sample_size))


if __name__ == "__main__":
    for method in ("thread", "process"):
        print(f"{method}: {run_batch(sample_score, [4, 3], backend=method)}")
