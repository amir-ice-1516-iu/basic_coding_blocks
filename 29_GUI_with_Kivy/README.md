# 29. GUI with Kivy: keep display logic out of the UI toolkit

![A simulated reading and the last state feed a pure presenter, then Kivy renders the resulting status.](lab/flow.svg)

Flow: Enter reading | Validate input | Apply hysteresis | Render status

**When to use it:** A touch-panel application needs to show equipment status.
Keeping validation and state transitions in an ordinary Python function lets
you test behavior on a headless build server. Hysteresis means using separate
thresholds to activate and clear a display so it does not flicker near one
cutoff.

## Run without a display

From this topic folder:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo:

```text
72.0 °C | Normal
81.0 °C | ALARM
77.0 °C | ALARM
74.0 °C | Normal
```

## Copy / adapt

Copy the pure [presenter](lab/block.py). Construct a `ViewState`, then call
`present_temperature(raw, prior, clear_below=75, trip_at=80)` and retain the
returned state. A numeric sample at or above the trip level activates the
display; a valid sample below the clear level deactivates it. Invalid input
adds an error and keeps the previous display and alarm; bad threshold
configuration raises `ValueError`. Replace demo limits and units with those
specified by your product.

The [optional Kivy adapter](lab/kivy_app.py) uses the same presenter.
To open it, use a display-capable environment with Kivy set up following the
[official install guide](https://kivy.org/doc/stable/gettingstarted/installation.html),
then run `python lab/kivy_app.py`. The adapter was syntax-checked, not launched
on a graphical display. No optional library is required by the regular demo
or tests.

Do not block the real GUI event loop with hardware I/O. Read on an appropriate
worker, marshal changes to the UI thread, and make stale/no-data state
visible. This visual alarm demo does not perform any protective action or
replace a safety interlock.

**Try it:** Change the clear level to 70 and add a test showing why a 74 °C
sample does not clear an already-active alarm.
