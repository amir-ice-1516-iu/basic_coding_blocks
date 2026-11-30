"""A reusable one-shot thread with a cooperative stop and observed outcome."""
from collections.abc import Callable
from threading import Event, Thread


class WorkerFailed(RuntimeError):
    """The job did not finish successfully."""


class StopWorker:
    """Owner starts, requests stop, and joins; those lifecycle calls are serial."""

    def __init__(self, job: Callable[[Event], None]) -> None:
        self._job = job
        self._stop = Event()
        self._failure: BaseException | None = None
        self._thread = Thread(target=self._run, name="device-worker", daemon=False)

    def _run(self) -> None:
        try:
            self._job(self._stop)
        except BaseException as exc:
            # Transfer even a worker SystemExit to the owner; do not lose it silently.
            self._failure = exc

    def start(self) -> None:
        self._thread.start()

    def request_stop(self) -> None:
        """Signal only. A job must explicitly observe the event."""
        self._stop.set()

    def join(self, timeout: float | None = None) -> bool:
        """True when done, false on timeout; failed jobs raise WorkerFailed."""
        self._thread.join(timeout)
        if self._thread.is_alive():
            return False
        if self._failure is not None:
            raise WorkerFailed("background job failed") from self._failure
        return True


if __name__ == "__main__":
    entered = Event()

    def job(stop: Event) -> None:
        print("worker ready")
        entered.set()
        stop.wait()

    worker = StopWorker(job)
    worker.start()
    entered.wait()
    worker.request_stop()
    worker.join()
    print("worker stopped")
