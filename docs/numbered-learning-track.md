# The 33-lab learning track

Open one numbered folder at a time. Read its diagram, run its demo, run the
tests, then try changing one behavior. The new material is in each folder's
`README.md` and `lab/`. Do not run unrelated legacy code, notebooks, installers,
or binaries to follow this track.

## Quick start: Python 3.10 or newer

From the repository root:

```sh
python tools/run_numbered_labs.py 1 --demo
python tools/run_numbered_labs.py --demo
```

On Windows, use `py -3` in place of `python` if needed. The standard demos and
tests use the Python standard library. Some lessons include clearly marked
optional GUI or OpenSSL examples. The Tk, Kivy, and Qt UI windows and the
actual modem/hardware integration are not part of the automated checks.

Each chapter also supports a focused edit/test loop. From that numbered folder:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

A lab has three jobs: show a real pattern with made-up data, make failure
behavior visible, and explain what still needs verifying in your product.
The [Embedded C Field Kit](../embedded-kit/README.md) covers C11 and Linux
system calls specifically; these numbered lessons emphasize readable,
portable Python around the same engineering boundaries.

## Pick an integration path

- **Firmware and diagnostic tools:** 03 → 07 → 08 → 11 → 23 → 27 → 33.
- **Factory telemetry service:** 01 → 12 → 18 → 19 → 20 → 21 → 22 → 23.
- **Operator desktop tools:** 12 → 22 → 29 → 31 or 32.

Copy just the module you need. Read its contract, keep the applicable
licence, and run the same tests in your project. Then test real permissions,
input sizes, timing and target-specific I/O. The demo commands do not need
a device, external service, customer data or real credentials.

Every lab has a static block diagram. Labs **16, 20 and 33** also have short
GIFs showing the sequence. The walkthroughs are illustrations, not execution
traces. To regenerate visuals, run `python tools/render_numbered_visuals.py`;
add `--gifs` with Pillow and DejaVu Sans available.

### 01–06 · Foundations

- [01 · Validate configuration at the boundary](../1_Basic_Syntaxes/README.md)
- [02 · Keep machine output separate from diagnostics](../2_Standard_IO/README.md)
- [03 · Give a CLI predictable arguments and exit statuses](../3_CLI_IO/README.md)
- [04 · Save a bounded file snapshot without a partial replacement](../4_File_IO/README.md)
- [05 · Detect repeated events with a bounded LRU window](../5_Data_Structure/README.md)
- [06 · Merge fault intervals before measuring downtime](../6_Basic_Algorithms/README.md)

### 07–12 · Diagnosis and quality

- [07 · Bit manipulation: update one register field](../7_Bit_Manipulation/README.md)
- [08 · Debugging: keep the last useful events](../8_Basic_Debugging/README.md)
- [09 · Time complexity: find a telemetry time window](../9_Time_Complexity/README.md)
- [10 · Memory complexity: keep a bounded rolling average](../10_Memory_Complexity/README.md)
- [11 · Exception handling: classify startup failures](../11_Exception_Handling/README.md)
- [12 · Coding practice: separate decisions from I/O](../12_Standard_Coding_Practice/README.md)

### 13–18 · Concurrency and architecture

- [13 · OOP: compose a reporter with a sink](../13_OOP/README.md)
- [14 · Threading: own the worker lifecycle](../14_Threading/README.md)
- [15 · Multithreading: apply backpressure to a worker pool](../15_Multi_Threading/README.md)
- [16 · Race conditions: lock the check and the update together](../16_Race_Condition_Handling/README.md)
- [17 · Threads vs processes: keep the job interface, change the executor](../17_MP_thread_or_processes/README.md)
- [18 · Software architecture: separate policy from I/O using ports](../18_Software_Architectures/README.md)

### 19–24 · Data, operations and integrity

- [19 · Standard data formats: validate versioned JSON](../19_Standard_Data_Formats/README.md)
- [20 · SQL and RDBMS: idempotent SQLite inserts](../20_SQL_Query_RDBMS/README.md)
- [21 · Task automation: run on a monotonic schedule](../21_Repeatative_Task_Automation/README.md)
- [22 · Logging: structured events without raw payloads](../22_Error_Log_Generation/README.md)
- [23 · Log analysis: count events without loading a file](../23_Error_Log_Analysis/README.md)
- [24 · Hashes, shared-key authentication and signatures](../24_Digital_Signature_Hashing/README.md)

### 25–29 · Security, networking, audio and UI

- [25. Cryptographic Algorithms: store passwords with scrypt](../25_Cryptographic_Algos/README.md)
- [26. Networking: choose the most specific IP network](../26_Networking/README.md)
- [27. Network Programming: frame a byte stream safely](../27_Network_Programming/README.md)
- [28. Audio Programming: make a repeatable WAV fixture](../28_Audio_Programming/README.md)
- [29. GUI with Kivy: keep display logic out of the UI toolkit](../29_GUI_with_Kivy/README.md)

### 30–33 · Text, desktop UI and cellular IoT

- [30 · NLP: triage operator notes](../30_NLP/README.md)
- [31 · Tkinter: validate a settings form](../31_GUI_with_tkinter/README.md)
- [32 · PyQt5: model/view for telemetry](../32_GUI_with_PyQt5/README.md)
- [33 · GPRS / MQTT: modem connection lifecycle](../33_GPRS_MQTT_SIM800L/README.md)

