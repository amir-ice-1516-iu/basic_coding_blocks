# Embedded C Field Kit

Small C11 building blocks for people learning firmware or Embedded Linux.
Each block has a copy list, input and output contract, and failure tests.
The firmware headers need no heap, standard I/O, RTOS or vendor SDK.
The Linux modules are for **user space**, not for kernel drivers.

![Block diagram showing the same sensor-to-service data path split between portable firmware blocks and Linux user-space blocks](docs/media/embedded-toolkit-map.svg)

## Start here (no device needed)

On Linux, or in a Linux development environment such as WSL, with a C compiler
and Make installed, run from the repository root:

```sh
make -C embedded-kit demo
make -C embedded-kit test
```

Expect **First out: A**, **Button stable after 20 ticks** and **Frame CRC: DCB9**
in the demo. Start with one module, break one assumption in a test, and see what
the failure looks like. Read the [beginner's integration guide](docs/integration.md)
before moving any block onto a product.

| If you need to… | Copy this | What you must decide |
|---|---|---|
| Buffer bytes without a heap | [byte_ring.h](firmware/byte_ring.h) | Storage size and overflow policy; ISR/thread protection belongs to the caller |
| React to a button without blocking | [tick_debounce.h](firmware/tick_debounce.h) | Clock units, sampling cadence, debounce interval |
| Read/write compact packets | [wire_bytes.h](firmware/wire_bytes.h) | Wire byte order, field bounds, CRC variant |
| Read exactly N bytes within one budget | [io_deadline.h](linux/io_deadline.h) + [io_deadline.c](linux/io_deadline.c) | Exclusive nonblocking stream; what to do with a partial message |
| Open a serial port in raw 8N1 mode | [serial_port.h](linux/serial_port.h) + [serial_port.c](linux/serial_port.c) | Device ownership, baud, flow control and hardware requirements |
| Replace a small config file atomically | [file_replace.h](linux/file_replace.h) + [file_replace.c](linux/file_replace.c) | Trusted local directory, one writer, how to handle durability uncertainty |

## Watch the state change

**Firmware: a full ring rejects the new byte; popping one lets the writer wrap.**

![Animation of four buffer slots filling, rejecting a byte on full, then wrapping and accepting a new byte after a pop](docs/media/ring-buffer.gif)

**Linux: fragments can arrive in pieces, but the timeout is for the whole read.**

![Animation of poll and partial reads within a fixed deadline, returning partial bytes when time runs out](docs/media/exact-read.gif)

Both animations are teaching illustrations, not benchmark traces. The linked
guide also explains them in text. The GIF generator in
[`docs/media`](docs/media/) is optional; running the C code needs no Pillow.

## What is verified

On Linux with GCC 14, the demo and both test suites ran with strict warnings
as errors. The suites also passed AddressSanitizer and UndefinedBehaviorSanitizer
with leak detection disabled in the sandbox. Tests cover wraparound,
debouncing across rollover, bounds and CRC, partial reads, EOF, timeouts,
pseudo-terminal settings, and file replacement. No physical board, bench
UART, target cross-toolchain, RTOS, or power-loss recovery was tested.
Use these as reusable primitives, not as a certification of your product.
The repository's [GPLv3 licence](../LICENSE) is unchanged; review compatibility
before distributing anything that incorporates the code.
