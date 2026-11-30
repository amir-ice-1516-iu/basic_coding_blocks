# 11 · Error handling in C: return a precise status

![Validate bounded setting bytes and return an explicit status](lab/flow.svg)

C does not have language exceptions. A small status enum lets the caller distinguish an invalid API argument from bad data or a value outside the product range. Leave the previous valid configuration in place on failure.

## Run it (Linux or WSL, C11 compiler and Make)

```sh
make -C lab demo test
```

Expect `Accepted: 1000 ms`, followed by `Rejected: period must be 50..60000 ms; current=1000 ms`.

## Copy and adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c). `cb_parse_period(bytes, len, &period)` accepts one to five ASCII decimal digits and requires a value from 50 to 60,000 ms. A buffer need not end in NUL. Null API arguments, malformed bytes or length, and a value out of range have separate statuses. `cb_setting_message()` gives a fixed diagnostic that does not reveal input bytes. In production, preserve the original I/O error alongside the parse status rather than confusing a missing file with invalid settings.

**Integration limits:** The bytes must be readable for the given length. This parser ignores neither signs nor spaces: a protocol adapter must deliberately strip permitted framing. If you loosen the numeric range, keep the pre-multiply bound and re-test limit values.

**Try it:** Pass a buffer with an embedded NUL and verify that invalid input does not overwrite an existing period.

## Five C entries

Run the four extra entries with `make -C lab examples`. Each executable performs
its own checks and returns nonzero on a failed check.

| Entry | Industry use and guardrail |
| --- | --- |
| 01 · [Classified settings errors](lab/demo.c) | Keep the last good setting and return separate statuses for argument, syntax and range failures. |
| 02 · [Single cleanup path](lab/examples/02_cleanup.c) | Close a host fixture on success and injected failure without replacing the original failure status. |
| 03 · [Checked allocation size](lab/examples/03_checked_size.c) | Detect overflow before multiplying count by object size, without actually allocating. |
| 04 · [EOF versus short record](lab/examples/04_read_status.c) | Keep partial input from replacing a last good record. EOF and I/O errors are separate. |
| 05 · [Selective retry](lab/examples/05_bounded_retry.c) | Bound retry count and stop on permanent failures. Real integrations also need a deadline, backoff, and an idempotent operation. |
