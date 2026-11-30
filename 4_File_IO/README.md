# 04 · Save a bounded file snapshot without a partial replacement

![A checkpoint is written to a sibling temporary file, flushed and synced, and then atomically replaces the previous snapshot](lab/flow.svg)

Flow: Open sibling temp | Write and flush | Sync temporary file | Replace old snapshot

An edge service may save the most recent sample ID to resume work after a
restart. Writing directly over the live checkpoint can leave it incomplete
on a write failure. This lab stages a sibling temporary file and only
replaces the previous snapshot after the write and file sync succeed.

**Run from this folder** (Python 3.10+, standard library):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo: `sample_id=42`. It uses and cleans up its own temp directory.

## Copy and adapt

Copy [block.py](lab/block.py). Call `save_bytes(path, data)` with serialized
bytes and `load_bytes(path, max_bytes=limit)` with the application's size
limit. A file larger than the limit raises `ValueError`; missing paths and
I/O errors propagate. The replacement file may have different permissions
or metadata from the previous one.

Use regular local files under an app-owned existing directory with one writer.
This lab doesn't sync the parent directory, coordinate concurrent writers,
validate the data schema, or promise surviving sudden power loss. For stronger
Linux storage behavior, compare the [Embedded C Field Kit](../embedded-kit/README.md)
file replacement block, which distinguishes post-rename directory-sync failure.

**Try it:** Replace the sample with a small JSON record. On load, validate the
byte count, UTF-8, JSON syntax, and the type of each required field.

[See the tests](lab/test_block.py).
