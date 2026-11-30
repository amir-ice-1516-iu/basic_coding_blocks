# 22 · Logging: structured events without raw payloads

![An event code selects severity and approved fields are serialized to a single JSON log line.](lab/flow.svg)

Flow: Choose event code | Validate safe fields | Add UTC time | Emit one JSON line

**What you learn.** Structured logs use predictable keys instead of arbitrary prose so tools can count or filter events. An allowlist is safer than trying to redact secrets after accepting arbitrary strings. This module logs only an event code, a caller-approved non-secret source ID, a bounded attempt count and a UTC timestamp.

## Run from this folder

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo: one JSON line with `sample_timeout`, source `meter_sim`, attempt `2` and timestamp `2026-01-01T00:00:00Z`.

## Copy into a project

Copy `lab/block.py` after reviewing the repository licence. Pass your app's `logging.Logger` to `emit_event`, configure the handler for one-message-per-line output, and keep propagation/filter behavior explicit. Use a small event-code vocabulary with a separate level mapping. Bad codes, source syntax, counts and naive timestamps raise `ValueError`; no event is emitted.

**Limits.** A syntactically valid source ID could still contain a secret: only pass values your application design has classified as public or appropriate for the log. There is no sink delivery guarantee, rotation, rate limiting or retention policy in this module. Avoid logging credentials, raw frames, exception bodies or personally identifiable data.

**Try it.** Add an event for a disconnected meter and test both its log level and exact JSON fields. Then pass the line to the offline analyzer in [lesson 23](../23_Error_Log_Analysis/).
