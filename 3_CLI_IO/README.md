# 03 · CLI arguments and exit codes as a contract

![The CLI parses an explicit reading and bounds, compares against inclusive limits, and returns a documented status.](lab/flow.svg)

Service wrappers and CI jobs should use a command's exit code rather than
grepping its printed text. A repeatable threshold check demonstrates how to
keep misconfiguration separate from a genuine alarm.

From this chapter, run `make -C lab demo test examples`. The no-argument teaching
demo supplies reading 20 and prints **OK**. Then try:

```sh
lab/build/demo --help
lab/build/demo 35 --min 10 --max 30
echo "$?"
```

The second command prints **HIGH** and returns 1. In Bash, check
`$?` immediately after the call. For strict shell scripts, handle this
nonzero status explicitly, e.g. with an `if` rather than relying on `set -e`.

## Five industry patterns to run

Run the primary demo with `make -C lab demo` and all four additional
examples with `make -C lab examples`. Each checks its expected result.

1. **[Threshold command and exit codes](lab/demo.c)**: Differentiate a real sensor alarm from malformed command arguments.
2. **[Option terminator](lab/examples/02_option_terminator.c)**: Treat dash-prefixed filenames as data only when the caller explicitly ends option parsing.
3. **[Config precedence](lab/examples/03_config_precedence.c)**: Choose explicit CLI values before file values and safe defaults.
4. **[Numeric timeout units](lab/examples/04_parse_timeout_units.c)**: Require an unambiguous ms or s suffix and check conversion overflow.
5. **[Subcommand table](lab/examples/05_subcommand_table.c)**: Dispatch exact command names to functions instead of constructing shell commands.

## Copy into a project

Copy [block.h](lab/block.h) and [block.c](lab/block.c). Pass to
`cb_alarm_cli` a count and argument vector **excluding** the executable,
plus the two output streams. Accepted arguments are a reading first,
followed by exact `--min N` or `--max N` pairs. Defaults are 10 and 30;
numbers are decimal and at most six digits. Limits are inclusive.
Return codes are 0 for normal or help, 1 for an alarm, 2 for bad arguments,
and 3 for output failure. Usage errors go to stderr.

**Limit:** Remove the simulated no-argument fallback in a real tool that
requires explicit input. Document sensor units. This comparator does not
filter sensor noise or act as a safety interlock.

**Try it:** Add a quiet option without changing the alarm status. Verify
that output is empty but status 1 still reaches the caller.

[Runnable demo](lab/demo.c) · [Tests](lab/test_block.c)
