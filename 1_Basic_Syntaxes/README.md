# 01 · Validate configuration at the boundary

![A decoded configuration goes through name and value checks before becoming a typed runtime configuration](lab/flow.svg)

Flow: Raw settings | Check field names | Validate values | Frozen config

A gateway often starts with a JSON object from disk. Decode it once, validate
every input at the boundary, and hand the rest of the program a typed object.
This lab uses constants, branching, a dictionary, and a frozen dataclass to
make that hand-off explicit.

**Run from this folder** (Python 3.10+, standard library):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo: `Poll every 250 ms; batch size 8`.

## Copy and adapt

Copy [block.py](lab/block.py) under a descriptive name like `poll_config.py`.
Pass the decoded object to `parse_config(raw)`; it returns a `PollConfig`.
Specify `period_ms` (10–60,000). Optional `batch_size` is 1–256 and defaults
to 8; optional `enabled` must be a Boolean and defaults to true.

A typo, wrong shape, missing required field, or out-of-range value raises
`ValueError`. `True` is not accepted as a period, even though Python treats
`bool` as a subclass of `int`. Do not silently guess an alternative
configuration. Catch the validation error at startup and avoid enabling the
device until the operator corrects it.

**Boundary:** This validates values, not the source file or its trustworthiness.
Choose bounds that make sense for your target's sampling and queue budget.

**Try it:** Add `jitter_ms` with a default of zero and a maximum equal to the
period. Add tests for the default, maximum, and one invalid value.

[See the tests](lab/test_block.py).
