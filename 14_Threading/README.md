# 14 · Threading: own the worker lifecycle

![The owner starts a worker, sends it a cooperative stop signal, and joins it](lab/flow.svg)

Flow: Start owner worker | Run job | Signal stop | Join and inspect

A thread can wait on I/O while the main thread remains responsive. This lesson manages **one** non-daemon worker; the owner observes failure rather than letting the worker disappear. A threading event is a shared flag with a wait operation, not a force-stop mechanism.

**Use this for:** a single polling loop, periodic file scan, or blocking adapter with a documented I/O timeout. For a batch of independent jobs, use the next chapter's bounded pool instead.

## Run it

From this folder with Python 3.10+:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The demo prints `worker ready` and then `worker stopped`. That order is coordinated by an event, not by sleeps.

## Copy and adapt

Copy `lab/block.py` and the tests. Give `StopWorker(job)` a function taking the stop event. One owner calls `start()` once, `request_stop()` when needed, then `join(timeout)`. A false join means the worker is still alive, not that it was cancelled. A crashed job raises `WorkerFailed` on join with the original cause attached. Restarting or joining before startup raises `RuntimeError`.

Make waits interruptible with `stop.wait(period)`; set a real timeout on every hardware or I/O call so the thread can check the event again. This helper cannot kill hung native code and does not synchronize your application state. Do not use the daemon flag to hide missing cleanup.

**Try it:** make the job raise and inspect `WorkerFailed.__cause__`. Then replace a fixed periodic sleep with an interruptible event wait.
