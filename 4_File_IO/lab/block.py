"""Read a bounded local snapshot and write file replacements."""

import os
from pathlib import Path
import tempfile


def load_bytes(path: str | os.PathLike[str], *, max_bytes: int) -> bytes:
    """Reject an oversized snapshot without loading the entire file."""
    if type(max_bytes) is not int or max_bytes < 0:
        raise ValueError("max_bytes must be nonnegative")
    with Path(path).open("rb") as stream:
        data = stream.read(max_bytes + 1)
    if len(data) > max_bytes:
        raise ValueError("snapshot exceeds max_bytes")
    return data


def save_bytes(path: str | os.PathLike[str], data: bytes) -> None:
    """Flush and replace a snapshot in a trusted, existing parent directory."""
    target = Path(path)
    temporary: Path | None = None
    try:
        with tempfile.NamedTemporaryFile(mode="wb", dir=target.parent,
                                         prefix=f".{target.name}.", delete=False) as stream:
            temporary = Path(stream.name)
            stream.write(data)
            stream.flush()
            os.fsync(stream.fileno())
        os.replace(temporary, target)
        temporary = None
    finally:
        if temporary is not None:
            temporary.unlink(missing_ok=True)


def main() -> None:
    with tempfile.TemporaryDirectory() as folder:
        target = Path(folder) / "checkpoint"
        save_bytes(target, b"sample_id=42")
        print(load_bytes(target, max_bytes=32).decode("ascii"))


if __name__ == "__main__":
    main()
