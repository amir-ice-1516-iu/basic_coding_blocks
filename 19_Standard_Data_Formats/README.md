# 19 · Standard data formats

![Four-step bounded TSV decoder: envelope, fields, ranges, and parsed reading](lab/flow.svg)

This lab separates **wire format** from **application data**. The same sensor reading can be a simple UTF-8-compatible TSV record, a fixed-width binary field or a JSON object. Validate at the boundary before using any fields.

## Run from this chapter

```sh
make -C lab demo test examples
```

The demo decodes `meter-17 #42: 12500 mV`. To run only one extra, use `make -C lab run-03_network_order`.

| Entry | Example | Why it matters |
|---|---|---|
| 01 | [Parse versioned telemetry TSV](lab/demo.c) | Reject malformed or unsupported input without publishing partial data |
| 02 | [Emit canonical TSV](lab/examples/02_canonical_tsv.c) | Make text fixtures and cross-service round trips reproducible |
| 03 | [Pack a field in network byte order](lab/examples/03_network_order.c) | Keep the wire independent of CPU endianness and compiler padding |
| 04 | [Quote a CSV field](lab/examples/04_csv_field.c) | Preserve separators and quote characters in exported text |
| 05 | [Emit constrained JSON](lab/examples/05_json_emitter.c) | Show when a validated ASCII identifier is safe to interpolate |

Copy `lab/block.h` and `lab/block.c` for the bounded decoder. Pass a pointer and actual length rather than using `strlen` on a network buffer. `reading_parse` accepts `v1<TAB>device<TAB>seq<TAB>mV` with optional LF, returns `0` or `-1`, and leaves the output unchanged for invalid input. Device IDs are ASCII, at most 32 characters. Sequence is unsigned 32-bit; readings use integer millivolts bounded to ±1,000,000.

**Limits:** The decoder expects one complete record, not fragments. Where literal strings can contain arbitrary characters, use a vetted JSON writer rather than building general JSON with `printf`. CSV quoting does not neutralize spreadsheet formulas; treat spreadsheet-bound untrusted data separately. For a public protocol, pin framing, units, limits, and version negotiation.

**Try it:** Write a test for an embedded NUL near a field boundary. Then define how your protocol handles a device sequence resetting after a reboot.
