# 07 · Bit manipulation: update one register field

![Block diagram for masking, validating and decoding a 16-bit field](lab/flow.svg)

Flow: Read snapshot | Validate width | Clear and insert | Decode field

Device settings and wire protocols often pack several values into one word. This lab shows how to update one field while preserving every neighboring bit. Treat the word as a **snapshot**: the example does not access a physical register.

## Run it

From this folder (Python 3.10+; no packages or board):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo:

```text
Snapshot: 0xA50F -> 0xA55F
Decoded rate: 5
```

## Copy and adapt

Copy [lab/block.py](lab/block.py) and its tests. Define `Field(shift, width)` from the interface specification, then call `extract(word, field)` or `insert(word, field, value)`. A field is numbered from the least significant bit; `Field(4, 3)` therefore occupies bits 6:4. Its mask is `0x0070`: clear those bits, shift the replacement into position, then OR. Invalid field layout, non-integer inputs, and over-wide values raise `ValueError`; no silent truncation.

**Integrate carefully:** Byte order is a separate decoding step. On real MMIO, do not reuse a generic read-modify-write sequence for write-one-to-clear registers, self-clearing flags, or registers shared with an interrupt. Use the silicon vendor's documented access method and synchronization. The [Embedded C Field Kit wire helpers](../embedded-kit/firmware/wire_bytes.h) cover portable byte decoding on a target.

**Try it:** Set bit 15 without touching bits 14:0. Add a test for a value that doesn't fit and explain why the rejection happens before any write.
