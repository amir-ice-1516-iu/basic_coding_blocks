# 15 · Multithreading: apply backpressure to a worker pool

![A lazy input source feeds limited pending jobs to workers, whose results leave in input order](lab/flow.svg)

Flow: Read lazy input | Cap pending jobs | Run worker pool | Yield in input order

A pool limits how many jobs run at once; that alone does not limit how much work the program **queues**. This example only pulls more input when an in-flight result is consumed, bounding memory for large or slow streams. Results are returned in input order.

**Use this for:** reading or decoding many independent device reports or files when operations are I/O-bound. If jobs often wait on one slow item and ordering is unimportant, an unordered design suits that workload better.

## Run it

From this folder with Python 3.10+:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The synthetic hex example prints `[10, 15, 20]`. It is for learning, not a performance benchmark.

## Copy and adapt

Copy `lab/block.py` and its tests. Iterate `bounded_map(task, items, workers=4, max_in_flight=8)`; both limits must be positive integers. Task exceptions are raised at their ordered result; a source exception also stops iteration and shuts the pool down. Input order can cause head-of-line blocking. Do not submit nested jobs that wait for the same pool to free a worker.

Use `contextlib.closing(...)` if you may leave the loop early. Closing cancels jobs that have not started when possible and waits for already-running jobs, so put deadlines on their I/O. No thread can be force-stopped. If results or inputs are large, separately cap per-job memory; this helper bounds the **number** of in-flight jobs.

**Try it:** change the limits and use a counter in the input iterator to see when each item is pulled.
