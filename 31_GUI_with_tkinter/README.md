# 31 · Tkinter: validate a settings form

![Entry fields feed a pure validator and return a value or field error](lab/flow.svg)

Flow: Read two entries | Validate fields | Check ordering | Show safe result

An operator should get a useful input error without a half-applied configuration.
Separate the data contract from widgets so you can test it without a display.

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expect `Accepted: 2.00 to 8.00 C`. Copy `lab/block.py` to reuse
`parse_limits(low, high)`. It returns immutable `Limits` containing exact decimal
values, or raises `ValueError` for invalid text, a value outside −50…150 °C, or
an inverted/empty range. Those bounds are examples, not product specifications.

Optional: `python lab/gui.py` opens a real form if Python has Tk and a display.
It validates only and does not save settings or control a device. GUI runtime
was not verified in the headless test environment.

**Try it:** enter a reversed range, fix it, and test the corrected input.
For a real product, add unit labels, operator confirmation, an atomic commit
path, and keep long-running I/O off the GUI thread.
