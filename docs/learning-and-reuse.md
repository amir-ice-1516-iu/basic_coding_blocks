# Learning and reuse

## 1. Start with streams

Run `python -m examples.replay_serial` from the repository root. Expect
`+SIMULATED: READY`, `+EVENT: 1`, and `OK` on separate lines. Change
the chunk boundaries and confirm the text stays the same.

To reuse, copy only `blocks/line_framer.py` into your project, keep the
applicable licence with it, then import it from its new location:

```python
from line_framer import LineFramer

framer = LineFramer(max_line_bytes=64)
assert framer.feed(b"PART") == []
assert framer.feed(b"IAL\r\n") == [b"PARTIAL"]
```

Keep one framer per connection. Call `reset()` on reconnect, and track
`dropped_lines` if oversized input matters. Feed bounded chunks; the
returned list grows with the number of complete lines in one chunk. The
protocol parser must distinguish unsolicited messages, replies, and deadlines.

## 2. Save a snapshot and handle temporary failure

Copy the relevant module rather than the whole archive. These examples use
only the Python standard library. Adjust module imports to your project.

```python
from atomic_json import write_json_atomic
from retry import retry

write_json_atomic("settings.json", {"sample_period_s": 10})

# operation must set its own timeout and be safe to repeat.
def read_cached_status():
    with open("settings.json", encoding="utf-8") as settings:
        return settings.read()

status = retry(read_cached_status, retry_on=(BlockingIOError,), attempts=3)
```

The file's parent directory must exist. A failed JSON serialization leaves a
previous snapshot untouched. If you need concurrent writes, atomic multi-file
updates, or recovery after power loss, use a suitable storage design instead.

## 3. Compare thread lifetime

The old numbered threading example detaches threads and relies on console
input to keep the process alive. Compare it with
[the C++20 example](../examples/joined_threads.cpp), which uses
scope-based joins and synchronization for each line. With GCC on Linux:

```sh
g++ -std=c++20 -Wall -Wextra -Werror -pedantic -pthread examples/joined_threads.cpp -o /tmp/joined-threads
/tmp/joined-threads
```

The worker lines can appear in any order. The final line must come last.
For Windows, use a C++20 toolchain with `std::jthread` and
`std::osyncstream`; this example has not been run on Windows.

## Before integrating into production

- Verify the licence and pin the revision you used. Carry its relevant tests
  into your own project; verify your target OS, runtime, and hardware.
- Document resource limits, timeout behavior, ownership of inputs, and how
  failures become visible. Use synthetic fixtures. Do not commit keys,
  credentials, real customer logs, generated binaries, or local environments.
- Add at least one failure/recovery test and one integration test for the
  actual calling project. Standalone tests do not certify a production system.
