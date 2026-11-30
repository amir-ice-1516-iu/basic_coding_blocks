# 19 · Standard data formats: validate versioned JSON

![A byte payload passes through a bounded UTF-8 JSON parser and a versioned schema before becoming a reading.](lab/flow.svg)

Flow: Bound input bytes | Decode UTF-8 JSON | Validate v1 fields | Return typed reading

**What you learn.** A data format is the wire representation; a schema defines which values your application can trust. Use this decoder at the boundary between a sensor or gateway message and your application logic. It rejects ambiguous duplicates, unknown fields and schema versions, and non-finite numbers rather than quietly coercing them.

## Run from this folder

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo: `meter-17 #42: 12.5`.

## Copy into a project

Copy `lab/block.py` after reviewing the repository licence. Rename it to something specific, such as `reading_format.py`, then call `decode_reading(payload)` with one UTF-8 JSON record as bytes. Handle `ValueError` by rejecting the record and incrementing a bad-input counter; don't log the raw payload. A success yields an immutable `Reading(device, seq, value)`. The v1 scheme allows an ASCII ID of 1–32 characters, an unsigned 32-bit sequence number and a finite value between −1e9 and +1e9.

**Limits.** This is a 4 KiB message decoder, not a socket framing protocol or a schema negotiation system. Split a stream into complete records in the transport layer. Specify physical units and sequence wrap semantics before connecting a real meter; use a different numeric representation if exact decimal precision matters.

**Try it.** Add a test for a missing `seq`. Then add a v2 schema with an explicit unit, while keeping v1 behavior intact.
