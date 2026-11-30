# 27. Network Programming: bounded stream framing in C

![Accumulate four header bytes, bound the length, collect the body, and deliver a frame.](lab/flow.svg)

**When to use it:** A protocol you own sends messages over UART, a pipe, or a
connected TCP stream. Reads may split a header or combine several messages.
This fictional protocol uses a four-byte big-endian payload length followed
by that many bytes. No networking is needed to learn it.

## Build and try

From this chapter, run:

```sh
make -C lab demo test
```

The demo feeds chunks of fictional input and prints `ready` and `ok` on
separate lines. Tests try every two-chunk split, including empty input,
oversized length, dropped input at EOF, and callback failure.

## Five runnable C examples

Run every example with `make -C lab examples`.

| # | Source | Reuse pattern |
|---|---|---|
| 01 | [Incremental frame decoder](lab/demo.c) | Accumulate a bounded frame and recognize partial EOF |
| 02 | [Frame encoder](lab/examples/02_encode_frame.c) | Write a big-endian size before exact payload bytes |
| 03 | [Stream round-trip](lab/examples/03_stream_socketpair.c) | Replay a message in short reads over a local socket pair |
| 04 | [Readiness probe](lab/examples/04_poll_readiness.c) | Verify POLLIN before reading a pipe |
| 05 | [Datagram boundaries](lab/examples/05_datagram_boundaries.c) | Contrast datagrams with a stream using only a local socket pair |

No program connects to an external host or listens on a network port. A production
read loop needs its own deadlines and should handle readiness races and hangup;
the local demos are intentionally short and controlled.

## Copy / adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c). Keep a decoder and a
fixed-size payload buffer for each authorized stream. Initialize with
`frame_init`, feed bytes with `frame_feed`, then call `frame_finish` once
you actually get EOF. Each complete payload reaches your callback in order,
including empty payloads. Its storage is borrowed until the callback returns:
copy any bytes you need afterward. It must not reenter the same decoder.
Check all return values; stop using the stream after an invalid frame or
callback failure. Caller-owned storage must not overlap incoming chunks.

The decoder performs no allocation or I/O. This is a custom framing example,
not a network server or a substitute for an existing protocol. The application
must handle concurrent endpoints, deadlines, backpressure, payload semantics,
and authentication as appropriate. Keep decoded queues bounded too.
See the [Embedded C Field Kit](../embedded-kit/README.md) for a separate example
of a nonblocking Linux stream read with a single deadline.

**Try it:** Feed a frame one byte at a time, and then feed another but stop
before the last byte. Confirm the callback fires once and EOF reports the
incomplete frame.
