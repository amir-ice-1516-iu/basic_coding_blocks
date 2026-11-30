"""Write a UTF-8 JSON snapshot without exposing a partially written target."""
import json
import os
from pathlib import Path
from tempfile import NamedTemporaryFile


def write_json_atomic(path: str | os.PathLike[str], value: object) -> None:
    """Replace a snapshot on successful serialization; the parent must exist.

    Intended for app-owned directories and one writer. Not a lock, transaction
    log, permission-preserving edit, or guarantee against host power loss.
    """
    target = Path(path)
    tmp = None
    try:
        with NamedTemporaryFile(mode="w", encoding="utf-8", newline="\n",
                                dir=target.parent, prefix=f".{target.name}.",
                                suffix=".tmp", delete=False) as stream:
            tmp = Path(stream.name)
            json.dump(value, stream, ensure_ascii=False, allow_nan=False)
            stream.write("\n")
            stream.flush()
            os.fsync(stream.fileno())
        os.replace(tmp, target)
    finally:
        if tmp is not None:
            tmp.unlink(missing_ok=True)
