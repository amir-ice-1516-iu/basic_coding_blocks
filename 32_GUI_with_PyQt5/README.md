# 32 · PyQt5: model/view for telemetry

![A bounded telemetry snapshot is validated, formatted, and exposed to a table](lab/flow.svg)

Flow: Read snapshot | Bound and validate | Format rows | Render table

Use a table model instead of wiring presentation code straight to a live device.
Treat a missing reading as missing, not zero. The deterministic projection is
independent of Qt and can be tested without a window.

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expect `pump-A | 18.50 | Alarm` and `pump-B | — | No data`. Copy
`lab/block.py` and supply an iterable of `Reading(sensor, value, alarm)`.
`table_rows` returns immutable display rows sorted by sensor name; invalid
names, duplicates, non-finite numbers, and over-budget snapshots are rejected.

Optional: with PyQt5 installed in a dedicated environment and a display, run
`python lab/gui.py`. The adapter uses `QAbstractTableModel` and shows a
read-only synthetic snapshot. The optional Qt runtime was not tested here.
For deployment, validate framework licensing, units, freshness and alarm
semantics. Send GUI updates to the GUI thread; do not block it with device I/O.

**Try it:** add a real numeric zero and verify that it is not rendered as missing.
