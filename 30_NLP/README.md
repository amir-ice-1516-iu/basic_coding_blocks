# Rule-based triage for embedded logs

Use a small, deterministic text classifier when an embedded gateway emits short English messages and a neural model or external service would add unnecessary complexity. The C API accepts a buffer plus its length; no allocation or NUL terminator is required.

![Rule-based triage for embedded logs flow](lab/flow.svg)

## Try it

From this folder on Linux or WSL:

```sh
make -C lab demo test examples
```

| Entry | Learn by running |
| --- | --- |
| 1. [demo.c](lab/demo.c) | Tokenize by ASCII letter runs and classify by fixed severity priority. |
| 2. [02_delimited_token.c](lab/examples/02_delimited_token.c) | Read comma-delimited tags as exact fields; distinguish `fault` from `faulty`. |
| 3. [03_normalize_ascii.c](lab/examples/03_normalize_ascii.c) | Make a bounded, case-insensitive deduplication key. |
| 4. [04_confusion_counts.c](lab/examples/04_confusion_counts.c) | Measure false positives and missed alerts using labeled test messages. |
| 5. [05_structured_override.c](lab/examples/05_structured_override.c) | Prefer trusted structured event type over ambiguous free text. |

## Reuse it

Copy `lab/block.h` and `lab/block.c` together. Example-specific functions are small enough to extract, but review their assumptions and bring along the matching tests.

`triage_ascii()` runs in O(n) time with constant auxiliary storage. Keep the input bounded at the upstream receive boundary. For a real incident pipeline, structured codes take precedence; do not use free text as a safety interlock. The rule set does not understand phrases like “not overheat”, natural-language context, or Unicode.

**Exercise:** Add a labeled test for `no overheat`. Decide whether to rely on an explicit status flag instead of adding another brittle keyword rule.
