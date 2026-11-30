# 07 · Bit manipulation: change one packed field

![Validate, mask and decode a 16-bit snapshot](lab/flow.svg)

A software register image or protocol word often packs multiple values together. Clear just the field you intend to change, then insert the new value without disturbing other bits.

## Run it (Linux or WSL, C11 compiler and Make)

```sh
make -C lab demo test
```

Expect `0xA50F -> 0xA55F (rate 5)`. Tests exercise every valid position and width with a range of values, check preservation of neighbors, and reject impossible fields.

## Copy and adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c) into your project, compile the C file, and include the header. `cb_field_get(word, shift, width, &value)` masks a field and moves it down to bit zero. `cb_field_set(word, shift, width, value, &updated)` replaces the field. Both return `false` for invalid bounds or an absent output; an over-wide replacement is rejected rather than truncated. Failure never alters the output. A width of 16 is supported at shift zero because internal calculations use 32-bit words.

**Integration limits:** This is integer math, not MMIO. Never apply a generic read-modify-write to a write-one-to-clear register or a register shared with an ISR without checking the hardware access contract. Decode byte order before accessing fields; avoid implementation-dependent C bitfields for wire data.

**Try it:** Toggle bit 15 through the field API and show in a test that all lower bits survived.

## Five C entries

Run the four extra entries with `make -C lab examples`. Each executable performs
its own checks and returns nonzero on a failed check.

| Entry | Industry use and guardrail |
| --- | --- |
| 01 · [Packed field read/write](lab/demo.c) | Apply shift/mask pairs to a software snapshot. Keep hardware register policy separate. |
| 02 · [Flag masks](lab/examples/02_flag_masks.c) | Set, clear, or test noncontiguous flags. Clearing wins on overlap; preserve unrelated bits. |
| 03 · [Wire byte order](lab/examples/03_wire_endian.c) | Encode/decode a big-endian 16-bit field; reject short input/output. Portable even on unaligned buffers. |
| 04 · [Signed packed value](lab/examples/04_signed_field.c) | Decode a 12-bit two’s-complement value without a signed right shift or out-of-range cast. |
| 05 · [CRC-8/SMBus](lab/examples/05_crc8.c) | Use the protocol’s variant and a check vector. Detects accidental corruption, not authenticity. |
