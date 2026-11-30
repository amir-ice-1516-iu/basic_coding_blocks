# From an example to your product

A **byte stream** gives you bytes in order but not complete messages. A
**timeout budget** is the total time you allow for a whole operation. A
**monotonic clock** measures elapsed time without following edits to the wall clock.
In firmware, an **ISR** is a function invoked by an interrupt; ordinary
main-loop code can be interrupted between updates to shared state.

## Firmware track: short steps without a board

### 1. Queue bytes by order of arrival

Copy `firmware/byte_ring.h`. Allocate storage that outlives the queue.

```c
uint8_t bytes[32], out;
eb_byte_ring queue;
if (!eb_ring_init(&queue, bytes, sizeof(bytes))) {
    /* Report configuration failure; do not start acquisition. */
}
if (!eb_ring_push(&queue, 0x41)) {
    /* Count a drop and ask the protocol layer to resynchronize if needed. */
}
if (eb_ring_pop(&queue, &out)) {
    /* Consume out here. */
}
```

Each push writes at the head and advances it, wrapping to zero when needed.
Each pop reads at the tail. This implementation uses all the slots. An empty
pop leaves the output unchanged, and a full push leaves the queue unchanged.
Use this from one execution context; **do not** share it between an ISR and a
task without a target-appropriate critical section. `volatile` alone will not
make it safe. If loss is forbidden, size the buffer from worst-case bursts
and choose a backpressure mechanism instead.

**Try it:** shrink the queue to one slot and explain why the second push fails.

### 2. Debounce a switch with elapsed ticks

Copy `firmware/tick_debounce.h`. Read an unsigned 32-bit tick counter from
your board support code. Initialise with a known level and interval. In
your periodic task call `eb_debounce_update(&button, raw_level, tick)`; when
it returns true, act on `button.stable`. The candidate timer resets each
time a different sample arrives. A 20-tick delay means 20 ms only if your
tick runs at 1 kHz. Unsigned subtraction handles wraparound provided a full
counter period has not passed unnoticed. Debounce is not a substitute for
hardware filtering or safe control logic.

![An eight-bit example showing unsigned elapsed time crossing the counter wrap](media/tick-wrap.svg)

**Try it:** step through the rollover case in `tests/test_firmware.c`.

### 3. Decode bytes safely

Copy `firmware/wire_bytes.h`. Check the outer frame length before using
any offset; pass the **remaining** buffer length to `eb_read_le32`.
Little-endian puts the least significant byte first. Do not cast a byte
buffer to a C struct: alignment, padding and byte order can differ. Use
CRC only when the protocol specifies the exact variant and byte coverage.
CCITT-FALSE's check vector is ASCII `123456789 -> 0x29B1`. It catches
accidental corruption; it does not authenticate a sender.

## Embedded Linux track: one board-side service

### 4. Set up a serial port, then read with one deadline

Copy `linux/serial_port.[ch]` and `linux/io_deadline.[ch]`. Build the two
.c files into your executable and include both headers. Given a tty your
process owns and has permission to use:

```c
int fd = eb_serial_open(device_path, B115200);
if (fd < 0) {
    /* Record errno without exposing secrets or running the app as root. */
    return -1;
}
unsigned char msg[8];
struct eb_io_result r = eb_read_exact(fd, msg, sizeof(msg), 250);
close(fd);
if (r.status != EB_IO_OK) {
    /* r.transferred bytes are valid. Do not parse an incomplete message. */
    return -1;
}
```

Raw 8N1 disables software and hardware flow control here. Confirm that the
device actually expects this configuration and check voltage levels,
permissions and competing processes. Opening/configuring some adapters
can toggle control lines. This helper does not restore tty settings, handle
hotplug or claim a serial port exclusively at the OS level.

Exact read works on exclusively managed nonblocking streams, not regular
files or datagrams. It recomputes remaining time after interrupts and
fragmented reads; it does not restart the budget. A pipe or socket close can
produce buffered bytes before EOF. Plan explicit resynchronization after a
partial timeout; continuing halfway into your next frame can misparse data.
A wall-clock wake-up can still run late when Linux schedules your thread.
For AT commands, the next layer must separate unsolicited lines from replies.

**Try it:** change the expected length in the pipe test and predict which
status and byte count you get.

### 5. Replace a local configuration file

Copy `linux/file_replace.[ch]`. Call `eb_file_replace(path, data, len)`
with the path and complete bytes. The destination must be in an app-owned,
stable directory. This is not a multi-writer lock or storage for secrets
shared across privilege boundaries.

![Four stages of atomic file replacement with a distinct pre-rename failure and post-rename durability outcome](media/atomic-replace.svg)

The temporary file is written and synced first. Then rename makes the new
file visible to fresh opens. Syncing the directory asks the filesystem to
persist that name change. If the return is `EB_REPLACE_FAILED`, rename did
not succeed. With `EB_REPLACE_SYNC_UNCERTAIN`, rename succeeded but directory
sync failed; do not assume the old file is still active and do not blindly
retry. It creates a private replacement file rather than copying prior
permissions, owner, ACLs, or extended attributes. Keep critical storage
behind a verified recovery design; test abrupt power loss on your hardware.

## The last mile is your job

- Copy only the selected module(s) and the applicable licence. Add the
  provided tests to your project and pin the version you copied.
- For firmware, cross-compile and inspect stack use, timing, and RAM; prove
  limits with your real input rate and fault-injection cases. For Linux,
  repeat against your actual device, libc, filesystem and permissions.
- Add product-specific metrics for overruns and timeouts. Use serial logs,
  protocol tests and intentional disconnects before relying on a deployment.
  Do not use sample code unreviewed for safety interlocks or security decisions.
- Primary reference: [Linux termios](https://man7.org/linux/man-pages/man3/termios.3.html),
  [poll](https://man7.org/linux/man-pages/man2/poll.2.html), and
  [fsync](https://man7.org/linux/man-pages/man2/fsync.2.html).
