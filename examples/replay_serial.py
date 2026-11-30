"""Run from the repository root: python -m examples.replay_serial."""
from blocks.line_framer import LineFramer


def main() -> None:
    framer = LineFramer(max_line_bytes=64)
    for chunk in (b"+SIMULATED: RE", b"ADY\r\n+EVENT: 1\r", b"\nOK\r\n"):
        for line in framer.feed(chunk):
            print(line.decode("ascii"))


if __name__ == "__main__":
    main()
