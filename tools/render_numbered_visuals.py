"""Regenerate SVGs using only Python. --gifs additionally needs Pillow + DejaVu Sans."""
from argparse import ArgumentParser
from html import escape
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
NAVY, PANEL, LINE = "#0c172b", "#172b48", "#46668a"
WHITE, MUTED, MINT = "#f4f8ff", "#b8cbe1", "#7ef0d6"
PALE, DARK = "#345375", "#0a1c32"
PICKS = {16, 20, 33}


def split_label(text):
    # Keep diagram labels legible even if a contributor uses a long phrase.
    if len(text) <= 16 or " " not in text:
        return [text]
    marks = [i for i, c in enumerate(text) if c == " "]
    split = min(marks, key=lambda i: abs(i - len(text) / 2))
    return [text[:split], text[split + 1:]]


def svg(number, labels):
    x_pos = (36, 264, 492, 720)
    esc = escape
    description = " → ".join(labels)
    items = [
        '<svg xmlns="http://www.w3.org/2000/svg" width="950" height="250" viewBox="0 0 950 250" role="img" aria-label="' + esc(description, quote=True) + '">',
        f'<title>Topic {number:02d} · operating flow</title><desc>{esc(description)}</desc>',
        f'<rect width="950" height="250" rx="18" fill="{NAVY}"/>',
        '<g font-family="DejaVu Sans, system-ui, sans-serif">',
        f'<text x="36" y="39" fill="{MINT}" font-size="16" font-weight="700" letter-spacing="2">BASIC CODING BLOCKS  ·  LAB {number:02d}</text>',
        f'<text x="36" y="78" fill="{WHITE}" font-size="29" font-weight="700">How this block works</text>',
    ]
    for i, (x, label) in enumerate(zip(x_pos, labels)):
        if i:
            items.append(f'<path d="M{x-37} 146h30m-7-5 7 5-7 5" stroke="{MINT}" fill="none" stroke-width="2"/>')
        items.extend([
            f'<rect x="{x}" y="104" width="191" height="102" rx="12" fill="{PANEL}" stroke="{LINE}"/>',
            f'<text x="{x+14}" y="132" fill="{MINT}" font-size="12" font-weight="700" letter-spacing="1">STEP {i+1:02d}</text>',
        ])
        for row, part in enumerate(split_label(label)):
            items.append(f'<text x="{x+14}" y="{162+row*20}" fill="{WHITE}" font-size="15" font-weight="700">{esc(part)}</text>')
    items.append(f'<text x="36" y="230" fill="{MUTED}" font-size="13">Follow the sample input through the four stages; then try the exercise below the lab.</text></g></svg>')
    return "\n".join(items) + "\n"


def gif(path, number, labels):
    from PIL import Image, ImageDraw, ImageFont

    def font(size, bold=False):
        return ImageFont.truetype("DejaVuSans-Bold.ttf" if bold else "DejaVuSans.ttf", size)

    frames = []
    for step in range(4):
        im = Image.new("RGB", (760, 285), NAVY)
        d = ImageDraw.Draw(im)
        d.text((24, 20), f"LAB {number:02d}  /  FLOW WALKTHROUGH", fill=MINT, font=font(13, True))
        d.text((24, 50), "Follow the active step", fill=WHITE, font=font(28, True))
        for i, label in enumerate(labels):
            x = 24 + i * 182
            active = i == step
            if i:
                d.line((x - 21, 146, x - 3, 146), fill=MINT if active else PALE, width=2)
                d.polygon([(x - 3, 146), (x - 8, 142), (x - 8, 150)], fill=MINT if active else PALE)
            d.rounded_rectangle((x, 106, x + 156, 184), radius=10,
                                fill=MINT if active else PANEL, outline=LINE, width=1)
            d.text((x + 10, 116), f"{i+1:02d}", fill=DARK if active else MINT, font=font(12, True))
            for row, part in enumerate(split_label(label)):
                width = d.textlength(part, font=font(12, True))
                if width > 136:
                    raise ValueError(f"visual label too wide: {label}")
                d.text((x + 10, 140 + row * 15), part,
                       fill=DARK if active else WHITE, font=font(12, True))
        d.text((24, 219), f"Step {step + 1} of 4   ·   {labels[step]}", fill=WHITE, font=font(18, True))
        d.text((24, 252), "Teaching schematic, not a runtime trace.", fill=MUTED, font=font(12))
        frames.append(im)
    frames[0].save(path, save_all=True, append_images=frames[1:],
                   duration=[1400, 1400, 1400, 1900], loop=0, optimize=True)


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--gifs", action="store_true")
    args = parser.parse_args()
    for folder in sorted(ROOT.glob("[0-9]*_*")):
        if not (folder / "lab" / "block.py").exists():
            continue
        number = int(folder.name.split("_")[0])
        lines = (folder / "README.md").read_text(encoding="utf-8").splitlines()
        flow = next(line for line in lines if re.match(r"^Flow:\s+", line))
        labels = [p.strip().strip("`") for p in flow.split(":", 1)[1].split("|")]
        if len(labels) != 4 or not all(1 <= len(s) <= 24 for s in labels):
            raise ValueError((folder.name, labels))
        (folder / "lab" / "flow.svg").write_text(svg(number, labels), encoding="utf-8", newline="\n")
        if args.gifs and number in PICKS:
            gif(folder / "lab" / "walkthrough.gif", number, labels)


if __name__ == "__main__":
    main()
