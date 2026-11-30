"""Generate the two teaching GIFs next to this script (Pillow + DejaVu fonts).

Run: python make_gifs.py
Set DIAGRAM_FONT_DIR if DejaVuSans.ttf and DejaVuSans-Bold.ttf are elsewhere.
No runtime dependency is added to the C examples.
"""
from __future__ import annotations

import os
from functools import lru_cache
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

HERE = Path(__file__).resolve().parent
FONT_DIR = Path(os.environ.get("DIAGRAM_FONT_DIR", "/usr/share/fonts/truetype/dejavu"))
W, H, SCALE = 760, 392, 2
BG, PANEL, BORDER = "#0e1c2c", "#15283a", "#2f465d"
INK, SOFT = "#f5faff", "#beccdf"
MINT, LILAC, ALERT = "#73e8c4", "#afbfff", "#ffae9f"


@lru_cache
def font(size: int, bold: bool) -> ImageFont.FreeTypeFont:
    name = "DejaVuSans-Bold.ttf" if bold else "DejaVuSans.ttf"
    return ImageFont.truetype(str(FONT_DIR / name), size * SCALE)


class Frame:
    def __init__(self) -> None:
        self.image = Image.new("RGB", (W * SCALE, H * SCALE), BG)
        self.draw = ImageDraw.Draw(self.image)
        for y in range(13, H, 18):
            for x in range(14, W, 18):
                self.draw.ellipse(self.xy(x, y, x + 1, y + 1), fill="#1c3043")

    @staticmethod
    def xy(*values: int) -> tuple[int, ...]:
        return tuple(v * SCALE for v in values)

    def rect(self, x1: int, y1: int, x2: int, y2: int, fill: str,
             outline: str | None = None, radius: int = 10) -> None:
        self.draw.rounded_rectangle(self.xy(x1, y1, x2, y2), radius * SCALE,
                                    fill=fill, outline=outline, width=SCALE)

    def line(self, x1: int, y1: int, x2: int, y2: int, color: str, width: int = 1) -> None:
        self.draw.line(self.xy(x1, y1, x2, y2), fill=color, width=width * SCALE)

    def text(self, x: int, y: int, value: str, size: int = 15, *,
             color: str = INK, bold: bool = False, anchor: str = "lt") -> None:
        point = self.xy(x, y)
        fnt = font(size, bold)
        bbox = self.draw.textbbox(point, value, font=fnt, anchor=anchor)
        if bbox[0] < 0 or bbox[1] < 0 or bbox[2] > W * SCALE or bbox[3] > H * SCALE:
            raise ValueError(f"Text outside canvas: {value}")
        self.draw.text(point, value, font=fnt, fill=color, anchor=anchor)

    def header(self, kicker: str, title: str, subtitle: str, accent: str) -> None:
        self.text(30, 23, kicker, 13, color=accent, bold=True)
        self.text(30, 51, title, 31, bold=True)
        self.text(31, 96, subtitle, 15, color=SOFT)

    def progress(self, current: int, total: int, accent: str) -> None:
        for n in range(total):
            x = 590 + n * 16
            self.rect(x, 28, x + 10, 33, accent if n == current else BORDER, radius=2)
        self.text(729, 24, f"{current + 1:02d}/{total:02d}", 12, color=SOFT, anchor="rt")

    def foot(self, label: str, detail: str, color: str) -> None:
        self.rect(30, 308, 730, 370, PANEL, BORDER)
        self.text(45, 320, label, 15, color=color, bold=True)
        self.text(45, 345, detail, 14, color=SOFT)

    def final_image(self) -> Image.Image:
        return self.image.resize((W, H), Image.Resampling.LANCZOS)


RING_STEPS = [
    ("Start empty", "Storage has four slots. No allocated heap memory is needed.", ("", "", "", ""), 0, 0, "", False),
    ("Push A, then B", "A is first in line. The write index now points to the next free slot.", ("A", "B", "", ""), 0, 2, "A · B", False),
    ("Push C, then D", "All four slots are occupied. The write index wraps to slot 0.", ("A", "B", "C", "D"), 0, 0, "A · B · C · D", False),
    ("Try to push E: rejected", "The queue is full. Nothing is overwritten and the indices do not move.", ("A", "B", "C", "D"), 0, 0, "A · B · C · D", True),
    ("Pop A, then push E", "Slot 0 is reused. B is still the oldest byte, not E.", ("E", "B", "C", "D"), 1, 1, "B · C · D · E", False),
    ("Pop B", "The read index advances. FIFO means first in, first out.", ("E", "", "C", "D"), 2, 1, "C · D · E", False),
]


def ring_frames() -> list[Image.Image]:
    result = []
    for i, (label, detail, slots, read, write, order, rejected) in enumerate(RING_STEPS):
        f = Frame()
        f.header("FIRMWARE / FIXED-MEMORY QUEUE", "Ring buffer: fill and wrap",
                 "Four physical slots; values leave in arrival order.", MINT)
        f.progress(i, len(RING_STEPS), MINT)
        f.rect(30, 130, 730, 288, PANEL, BORDER)
        for n, item in enumerate(slots):
            x = 49 + n * 111
            f.rect(x, 154, x + 94, 212, "#214a4a" if item else "#1a3043",
                   MINT if item else BORDER)
            f.text(x + 9, 161, str(n), 12, color=SOFT)
            f.text(x + 47, 184, item or "–", 26, bold=True, anchor="mm")
            if n == read:
                f.text(x + 47, 226, "NEXT READ", 11, color=MINT, bold=True, anchor="mt")
            if n == write:
                f.text(x + 47, 247, "NEXT WRITE", 11, color=LILAC, bold=True, anchor="mt")
        f.line(491, 147, 491, 270, BORDER)
        f.text(513, 157, "LOGICAL QUEUE", 12, color=SOFT, bold=True)
        f.text(513, 181, order or "Empty", 20, bold=True)
        used = sum(bool(item) for item in slots)
        f.text(513, 221, f"{used} / 4 slots used", 14, color=SOFT)
        f.text(513, 246, "PUSH REJECTED" if rejected else "FULL" if used == 4 else "SPACE AVAILABLE",
               12, color=ALERT if rejected else MINT, bold=True)
        f.foot(label, detail, ALERT if rejected else MINT)
        result.append(f.final_image())
    return result


READ_STEPS = [
    ("Set the deadline once", "Ask for 6 bytes. Mark the absolute endpoint on the monotonic clock.", ("", "", "", "", "", ""), 0, "A / COMPLETE", False),
    ("Read 2 bytes at 30 ms", "Copy the chunk. The requested total is not yet complete.", ("A", "B", "", "", "", ""), 30, "A / COMPLETE", False),
    ("Read 2 more bytes at 65 ms", "Wait again, but use only the time left until the same deadline.", ("A", "B", "C", "D", "", ""), 65, "A / COMPLETE", False),
    ("Read the final 2 bytes at 90 ms", "All 6 bytes arrived before the deadline. Return success.", ("A", "B", "C", "D", "E", "F"), 90, "A / COMPLETE", False),
    ("New read, same 100 ms budget", "This run received only 4 bytes. The last chunk has not arrived.", ("A", "B", "C", "D", "", ""), 65, "B / TIMEOUT", False),
    ("Deadline reached: timeout", "Only 4 of 6 bytes arrived. A partial frame is not a success.", ("A", "B", "C", "D", "", ""), 100, "B / TIMEOUT", True),
]


def exact_read_frames() -> list[Image.Image]:
    result = []
    for i, (label, detail, slots, elapsed, scenario, timed_out) in enumerate(READ_STEPS):
        f = Frame()
        f.header("EMBEDDED LINUX / STREAM I/O", "Exact read: one deadline",
                 "A stream can split a single message into several reads.", LILAC)
        f.progress(i, len(READ_STEPS), LILAC)
        f.rect(30, 130, 730, 288, PANEL, BORDER)
        for n, item in enumerate(slots):
            x = 49 + n * 70
            f.rect(x, 149, x + 55, 192, "#343f68" if item else "#1a3043",
                   LILAC if item else BORDER, radius=8)
            f.text(x + 28, 171, item or "–", 21, bold=True, anchor="mm")
        f.text(497, 149, scenario, 12, color=ALERT if timed_out else LILAC, bold=True)
        f.text(497, 173, f"{sum(bool(item) for item in slots)} / 6 bytes copied", 17, bold=True)
        x0, x1, y = 55, 700, 239
        current_x = x0 + (x1 - x0) * elapsed // 100
        f.line(x0, y, x1, y, BORDER, 5)
        if elapsed:
            f.line(x0, y, current_x, y, LILAC, 5)
        f.line(x1, y - 12, x1, y + 10, ALERT, 2)
        f.draw.ellipse(f.xy(current_x - 5, y - 5, current_x + 5, y + 5),
                       fill=ALERT if timed_out else LILAC)
        elapsed_x = min(665, max(80, current_x))
        f.text(elapsed_x, y - 27, f"{elapsed} ms elapsed", 12, color=SOFT, anchor="mt")
        f.text(x0, y + 14, "start", 12, color=SOFT)
        f.text(x1, y + 14, "100 ms deadline", 12, color=ALERT, bold=True, anchor="rt")
        f.foot(label, detail, ALERT if timed_out else LILAC)
        result.append(f.final_image())
    return result


def save_gif(filename: str, frames: list[Image.Image], durations: list[int]) -> None:
    # Use one palette for all frames. This prevents the fixed elements blinking
    # because of independently chosen frame colors.
    palette_source = Image.new("RGB", (W, H * len(frames)))
    for idx, frame in enumerate(frames):
        palette_source.paste(frame, (0, idx * H))
    palette = palette_source.quantize(colors=160, method=Image.Quantize.MEDIANCUT)
    indexed = [frame.quantize(palette=palette, dither=Image.Dither.NONE) for frame in frames]
    indexed[0].save(HERE / filename, save_all=True, append_images=indexed[1:],
                    duration=durations, loop=0, optimize=True, disposal=1)


if __name__ == "__main__":
    save_gif("ring-buffer.gif", ring_frames(), [1900, 1600, 1600, 2200, 2100, 2600])
    save_gif("exact-read.gif", exact_read_frames(), [2000, 1600, 1700, 2100, 1900, 2800])
