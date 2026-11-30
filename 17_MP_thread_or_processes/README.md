# 17 · Threads vs processes: keep the job interface, change the executor

![A finite batch enters a thread or process executor and leaves in input order](lab/flow.svg)

Flow: Prepare small batch | Select executor | Run independent jobs | Collect in order

Threads share memory and are useful for blocking I/O. On typical CPython builds with the GIL enabled, separate processes can run pure-Python CPU work in parallel, but each has startup, memory and serialization overhead. This lesson shows the same small deterministic workload using both backends; it does not imply either is faster.

**Use this for:** short, finite independent batches such as parsing local fixtures. Use the bounded thread pool chapter for large streams rather than materializing an unbounded input or result list.

## Run it

From this folder with Python 3.10+:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo:

```text
thread: [14, 5]
process: [14, 5]
```

## Copy and adapt

Copy `lab/block.py` and the tests. Call `run_batch(task, items, backend="process", workers=2)` or select `"thread"`. Results follow input order. The input must be a finite sequence; invalid backend/worker settings raise `ValueError`, and task failures propagate. Processes use spawn. Keep startup inside `if __name__ == "__main__":` and define process jobs at module scope so they and their inputs/results can be serialized. Never accept arbitrary functions or serialized objects from untrusted users. Do not share open serial handles across workers; initialize or isolate actual per-process resources explicitly.

Pool shutdown waits for running work. A hung job can prevent completion; this helper does not promise per-job kill semantics. On small embedded targets, measure RAM, startup time and CPU utilization with your real workload before choosing a process pool.

**Try it:** change the input order and check that both backends return in that order. Then compare elapsed time for a realistic CPU batch, including executor startup.
