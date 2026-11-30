# 11 · Exception handling: classify startup failures

![Block diagram for loading settings and translating boundary failures](lab/flow.svg)

Flow: Read bounded bytes | Decode JSON | Validate schema | Return settings

A gateway should not quietly start with the wrong settings. Read a small file, validate every field, then hand immutable settings to the service. Tell the operator the difference between “cannot open the file” and “the file is malformed.”

## Run it

From this folder (Python 3.10+):

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected:

```text
meter-1: poll every 1000 ms
Rejected: period_ms must be an integer between 50 and 60000
```

## Copy and adapt

Copy [lab/block.py](lab/block.py). Call `read_settings(Path(...))`. It returns a frozen `Settings` or raises `ConfigAccessError` (I/O) or `InvalidConfigError` (bytes, parse or schema). Narrow `try` scopes and `raise ... from exc` retain the underlying cause but leave the public error short. Unknown and duplicate fields are rejected, as is a JSON boolean masquerading as an integer. Catch `ConfigError` at the application boundary to display a useful startup failure. Do not print unrestricted chained tracebacks or raw config into public logs.

**Limits:** The path is assumed to be an application-owned regular file; the read bound does not make arbitrary devices, FIFOs or untrusted paths safe. The validation rules are for this schema, not a general parser or policy engine. Do not automatically retry invalid input or treat an error as permission to use unsafe defaults.

**Try it:** Add a required sampling mode with a closed list, and test a missing mode, a misspelling, and a valid value.
