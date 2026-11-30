# Basic Coding Blocks

A learn-by-doing collection for Python and embedded-adjacent development.
Start with the small, tested modules below. The older numbered directories
are a study archive, not part of the tested toolkit.

## 33 numbered lessons

Work through the [numbered learning track](docs/numbered-learning-track.md) one folder at a time. Every topic has a runnable demo, tests, a diagram, and a short exercise. Use only the curated `lab/` files for this track; the older material beside them is not part of the test suite.

## Embedded C Field Kit

New to firmware or Embedded Linux? Start with the [Embedded C Field Kit](embedded-kit/README.md): six reusable C blocks, a hardware-free demo and tests, and step-by-step visual guides.

## Run your first example

From the repository root, with Python 3.10 or newer:

```sh
python -m examples.replay_serial
python -m unittest discover -s tests -v
```

The replay prints three lines from deliberately split fictional serial
messages. It does not need a modem, a network connection, or pip packages.
On Windows, use `py -3` if `python` is not on your PATH.

## Choose a block

| Block | Use it for | What to watch out for |
| --- | --- | --- |
| [Line framer](blocks/line_framer.py) | Splitting noisy or fragmented UART/TCP reads on newline | It frames bytes, not AT transactions; timeouts and command routing belong in the caller |
| [Atomic JSON writer](blocks/atomic_json.py) | Saving a small configuration snapshot without exposing a half-written file | Use an app-owned directory and one writer; this is not a database or a crash-durability guarantee |
| [Bounded retry](blocks/retry.py) | Retrying a safe read after selected transient failures | Set timeouts on the operation; do not blindly retry writes |
| [Joined threads](examples/joined_threads.cpp) | Learning C++20 worker lifetimes and line-safe console output | This is a complete example, not a scheduler or thread pool |

See the [learning and reuse guide](docs/learning-and-reuse.md) for drop-in
examples, expected behavior, and how to validate changes. See the
[roadmap](docs/roadmap.md) for what to build next.

## Repository boundaries

The numbered folders mix older experiments, placeholder files, generated
artifacts, and external study material. They are intentionally outside the
tested path. Do not run their installers, binaries, or network examples,
or reuse their data, before checking provenance, dependencies, and whether
the content is appropriate to share. No legacy dependency install is needed
for the curated examples.

The repository includes [GPL version 3 terms](LICENSE). Check the applicable
licence before copying code into a distributed product, particularly a
closed-source one. Third-party study material may have separate terms. Do not
assume that everything in the archive can be relicensed or redistributed.
