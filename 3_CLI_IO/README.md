# 03 · Give a CLI predictable arguments and exit statuses

![A sensor reading and limits are parsed, checked, classified, and converted into a status](lab/flow.svg)

Flow: Read CLI arguments | Check limits | Classify reading | Exit with status

Deployment scripts need more than a printed message. This lab uses
`argparse` and stable exit statuses so a human and a service wrapper can
make the same decision without searching logs for text.

**Run from this folder** (Python 3.10+, standard library):

```sh
python lab/block.py
python lab/block.py --help
python lab/block.py 35 --min 10 --max 30
python -m unittest discover -s lab -v
```

The no-argument demo prints `OK` (simulated reading 20). The explicit reading
35 prints `HIGH` and exits 1. In Bash check `echo $?`; in PowerShell use
`$LASTEXITCODE`.

## Copy and adapt

In [block.py](lab/block.py), `classify(reading, minimum, maximum)` contains
only the business rule. The CLI validates signed decimal inputs up to six
digits, accepts inclusive limits, and returns 0 for OK, 1 for an alarm, and 2
for bad arguments. `--help` exits 0. Reversed limits are usage errors.
Abbreviated long options are disallowed to avoid ambiguous operator scripts.

When shipping a command where input must be explicit, replace the teaching
fallback with `raise SystemExit(main())`. Publish the command's units and
exit codes. Do not use this comparator as a safety interlock or as a complete
alarm system; it has no hysteresis or sensor-health check.

**Try it:** Add `--quiet` that suppresses output but keeps the same exit code.
Add a test for an alarm in quiet mode.

[See the tests](lab/test_block.py).
