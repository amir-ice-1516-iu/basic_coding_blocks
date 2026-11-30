# Numbered C learning track

Each of the 33 numbered folders has **five runnable C examples**, a short
guide, a diagram, and a test suite. Start with the chapter README, then
look at `lab/block.h` for the public API, `lab/demo.c` for the first
entry, and `lab/examples/` for four different related patterns.

## Run on Linux or WSL

Install a C compiler and GNU Make. Labs 20, 24 and 25 additionally use
the SQLite or OpenSSL development headers and libraries. On Debian or
Ubuntu, the package names are `build-essential`, `libsqlite3-dev` and
`libssl-dev`. GUI chapters compile/test native C logic without launching
a GUI. The modem chapter needs neither a modem nor a broker to run.

```sh
sh tools/run_numbered_c_labs.sh 1         # Chapter 1
sh tools/run_numbered_c_labs.sh all       # All chapters
# Or, from any numbered folder:
make -C lab demo test examples
```

Each guide names the examples. To run just one extra, use
`make -C lab run-<example-stem>`, where the stem excludes `.c`.

## Choose a topic

| Chapter | Start here |
| --- | --- |
| 01 | [Fixed-width types, sensor scaling and bounds](../1_Basic_Syntaxes/README.md) |
| 02 | [Stream parsing, stdout/stderr and I/O status](../2_Standard_IO/README.md) |
| 03 | [Options, validation and process exit codes](../3_CLI_IO/README.md) |
| 04 | [Durable files, bounded reads and safe temporary files](../4_File_IO/README.md) |
| 05 | [Fixed-capacity data structures](../5_Data_Structure/README.md) |
| 06 | [Sorting, searching and common embedded algorithms](../6_Basic_Algorithms/README.md) |
| 07 | [Register fields, bit masks and wire encoding](../7_Bit_Manipulation/README.md) |
| 08 | [Trace buffers and diagnostic techniques](../8_Basic_Debugging/README.md) |
| 09 | [Algorithmic complexity and predictable lookup](../9_Time_Complexity/README.md) |
| 10 | [Fixed allocation and memory bounds](../10_Memory_Complexity/README.md) |
| 11 | [Status codes, cleanup and error propagation](../11_Exception_Handling/README.md) |
| 12 | [Separation of policy from hardware I/O](../12_Standard_Coding_Practice/README.md) |
| 13 | [Opaque handles and C interfaces](../13_OOP/README.md) |
| 14 | [Worker lifecycle and thread ownership](../14_Threading/README.md) |
| 15 | [Bounded multi-worker processing](../15_Multi_Threading/README.md) |
| 16 | [Race prevention and synchronization](../16_Race_Condition_Handling/README.md) |
| 17 | [Worker processes, IPC and cleanup](../17_MP_thread_or_processes/README.md) |
| 18 | [Ports, adapters and testable architectures](../18_Software_Architectures/README.md) |
| 19 | [Bounded wire formats and schema validation](../19_Standard_Data_Formats/README.md) |
| 20 | [SQLite transactions, bindings and idempotence](../20_SQL_Query_RDBMS/README.md) |
| 21 | [Periodic jobs, deadlines and retry policy](../21_Repeatative_Task_Automation/README.md) |
| 22 | [Structured diagnostic logging](../22_Error_Log_Generation/README.md) |
| 23 | [Log analysis and bounded aggregation](../23_Error_Log_Analysis/README.md) |
| 24 | [Hashing and signature verification with OpenSSL](../24_Digital_Signature_Hashing/README.md) |
| 25 | [Cryptographic APIs with OpenSSL](../25_Cryptographic_Algos/README.md) |
| 26 | [Addressing, CIDR and local network fundamentals](../26_Networking/README.md) |
| 27 | [Socket I/O, framing and deadlines](../27_Network_Programming/README.md) |
| 28 | [PCM audio and WAV handling](../28_Audio_Programming/README.md) |
| 29 | [C presenter logic for a Kivy UI](../29_GUI_with_Kivy/README.md) |
| 30 | [Deterministic text triage in C](../30_NLP/README.md) |
| 31 | [C validation and event logic for Tkinter](../31_GUI_with_tkinter/README.md) |
| 32 | [C snapshots and display rules for PyQt5](../32_GUI_with_PyQt5/README.md) |
| 33 | [SIM800L AT parsing and offline MQTT framing](../33_GPRS_MQTT_SIM800L/README.md) |

## Before copying into a product

Use the tests as a starting point. Confirm the API's buffer capacities,
ownership, error behavior and assumptions against your integration.
Examples that use POSIX, desktop libraries, threads or sockets are
host-side patterns, not MCU-ready drivers. Check behavior and resource
use on your target before release; these examples do not establish
system-level real-time, security, or safety guarantees.

The original numbered files are left in place as a historical archive.
Run the documented `lab/` entry points only. For six more hardware-free
C blocks, see the [Embedded C Field Kit](../embedded-kit/README.md).
