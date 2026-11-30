"""Optional Tk window. Does not persist settings or control equipment."""
import tkinter as tk
from tkinter import ttk
from block import parse_limits


def main() -> None:
    root = tk.Tk()
    root.title("Temperature limits · offline demo")
    pane = ttk.Frame(root, padding=20)
    pane.grid()
    low, high = tk.StringVar(value="2"), tk.StringVar(value="8")
    message = tk.StringVar(value="Enter a range, then validate.")
    for row, (label, variable) in enumerate((("Low (C)", low), ("High (C)", high))):
        ttk.Label(pane, text=label).grid(row=row, column=0, sticky="w", padx=(0, 12))
        ttk.Entry(pane, textvariable=variable).grid(row=row, column=1, pady=4, sticky="ew")

    def validate() -> None:
        try:
            limits = parse_limits(low.get(), high.get())
        except ValueError as error:
            message.set(str(error))
        else:
            message.set(f"Valid: {limits.low} to {limits.high} C (not saved)")

    ttk.Button(pane, text="Validate", command=validate).grid(row=2, column=0, pady=8)
    ttk.Label(pane, textvariable=message, wraplength=320).grid(row=3, column=0, columnspan=2, sticky="w")
    root.mainloop()


if __name__ == "__main__":
    main()
