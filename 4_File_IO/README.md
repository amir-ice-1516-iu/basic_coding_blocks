# 04 · Replace a checkpoint without exposing a partial write

![A local checkpoint is staged in a same-directory temporary file, synced, and renamed after success.](lab/flow.svg)

A collector can persist the last sample it processed and use it after
restart. Replacing the live file only after a complete write prevents a
reader opening the pathname from seeing a half-written snapshot.

From this chapter on Linux, run `make -C lab demo test examples`.
The demo creates a temporary directory, prints **sample_id=42**, and removes
the temporary files.

## Five industry patterns to run

Run the primary demo with `make -C lab demo` and all four additional
examples with `make -C lab examples`. Each checks its expected result.

1. **[Bounded checkpoints](lab/demo.c)**: Write a same-directory replacement and reject data larger than the caller buffer.
2. **[Bounded append](lab/examples/02_append_record.c)**: Use an append-mode descriptor and reject malformed records. A short write may leave a partial tail.
3. **[Positional read](lab/examples/03_positional_read.c)**: Read at an explicit byte offset without moving the shared file position.
4. **[Exclusive creation](lab/examples/04_create_once.c)**: Create a private file once and refuse an existing name without truncating it.
5. **[Write only on change](lab/examples/05_save_only_changed.c)**: Skip identical writes to reduce needless storage churn; keep a single writer.

## Copy into a project

Copy [block.h](lab/block.h) and [block.c](lab/block.c).
`cb_snapshot_write(path, bytes, length)` writes a private sibling temp file,
syncs it, closes it, then renames it. `cb_snapshot_read(path, buffer, capacity,
&size)` reads at most the caller's capacity, probing one extra byte to reject
an oversized file with `EFBIG`. Each function returns 0 on success or -1
with `errno`. On read error, the output size is unchanged but the byte
buffer may have been partially written, so never parse it. Reads reject
symlinks at the final component and nonregular files rather than waiting
on a FIFO.

**Limit:** Linux userspace, trusted local directory, one writer, saved data up
to 1 MiB. This is atomic replacement at the name, not parent-directory
durability after power loss. It does not preserve the old file's metadata
or handle hostile path components, network filesystems, or a crash before
cleanup. Do not equate a data fsync with syncing the directory; see the
[Embedded C Field Kit](../embedded-kit/README.md) for a separate example.

**Try it:** Change the capacity to four bytes and confirm the caller
handles `EFBIG` without using the incomplete bytes.

[Runnable demo](lab/demo.c) · [Tests](lab/test_block.c)
