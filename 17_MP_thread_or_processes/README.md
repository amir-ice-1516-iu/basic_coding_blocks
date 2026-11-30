# 17 · Threads versus processes: share or isolate

![A thread shares the caller’s memory, while a separate child is spawned and reaped for its exit status](lab/flow.svg)

A thread can produce a result in the caller’s memory. A separate process needs explicit interchange, such as an exit status, file or pipe. Here a simple thread writes to a caller-owned integer, then a child process runs a fixed local helper and the parent collects its exit status.

```sh
make -C lab demo test
```

From this folder, expect `thread result=14, child exit=3`. Tests check argument preservation, a missing executable on Linux, a nonzero exit, and signal termination.

## Copy and adapt

Copy `lab/block.h` and `lab/block.c` to reuse the POSIX process helper. The demo also uses `-pthread`. Call `process_run(path, argv, out)` with a trusted explicit executable path and null-terminated argument list; no shell parsing or PATH search occurs. A positive return denotes a launch/wait error. Return 0 means the child has been reaped; distinguish its exit code from a terminating signal using `out.state`. Some systems may report failed child setup as exit 127. Do not have a separate signal handler or thread reap this helper’s child.

Use allowlisted helpers and separately validate argument values; skipping the shell does not make arbitrary programs or arguments safe. The child inherits the environment and non-close-on-exec descriptors. Configure least-privilege and descriptor/environment isolation for any deployment with sensitive resources. This code waits indefinitely; add externally supervised deadlines for real workloads and never start an untrusted helper. This is Linux user space, not MCU code.

**Try it:** change the helper to return 6 and observe that the process helper still returns 0 while the child’s exit code changes.

## Five runnable examples

Run them all from this folder with `make -C lab demo examples test`. The short demonstrations use assertions to check known outcomes; they are not drop-in service loops. Keep assertions enabled when running them. When adapting a demonstration, handle runtime errors explicitly.

| # | Entry | Industry pattern |
|---|---|---|
| 1 | [Thread result and process exit](lab/demo.c) | Compare shared caller memory with a reaped child exit status; no shell or PATH lookup. |
| 2 | [Anonymous pipe](lab/examples/02_pipe_result.c) | Transfer an explicit byte count and close unused pipe ends; fork in a single-thread demo. |
| 3 | [Shared mapping](lab/examples/03_shared_mapping.c) | Use a Linux shared anonymous mapping; one writer, no read until after wait. |
| 4 | [Minimal child environment](lab/examples/04_explicit_child_env.c) | Pass only intended variables; fd and privilege controls remain separate. |
| 5 | [Direct-child supervision](lab/examples/05_supervised_child.c) | Poll status, terminate a test child and reap it; production needs real deadlines and graceful shutdown. |
