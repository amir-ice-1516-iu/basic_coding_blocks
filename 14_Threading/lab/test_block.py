from threading import Event
import unittest

from block import StopWorker, WorkerFailed


class WorkerTests(unittest.TestCase):
    def test_stop_is_cooperative_and_join_timeout_is_distinct(self):
        entered = Event()
        exited = Event()

        def job(stop):
            entered.set()
            stop.wait()
            exited.set()

        worker = StopWorker(job)
        worker.start()
        try:
            self.assertTrue(entered.wait(2))
            self.assertFalse(worker.join(0))
            self.assertFalse(exited.is_set())
        finally:
            worker.request_stop()
            self.assertTrue(worker.join(2))
        self.assertTrue(exited.is_set())

    def test_failure_surfaces_with_cause(self):
        def job(stop):
            raise ValueError("invalid sample")

        worker = StopWorker(job)
        worker.start()
        with self.assertRaises(WorkerFailed) as failure:
            worker.join(2)
        self.assertIsInstance(failure.exception.__cause__, ValueError)

    def test_join_before_start_errors_and_restart_errors(self):
        worker = StopWorker(lambda stop: None)
        with self.assertRaises(RuntimeError):
            worker.join()
        worker.start()
        self.assertTrue(worker.join(2))
        with self.assertRaises(RuntimeError):
            worker.start()
