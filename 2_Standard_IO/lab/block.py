"""Filter a stream of JSON Lines while keeping diagnostics separate."""

import io
import json
from typing import BinaryIO, TextIO


def _unique_fields(pairs: list[tuple[str, object]]) -> dict[str, object]:
    record: dict[str, object] = {}
    for key, value in pairs:
        if key in record:
            raise ValueError("repeated JSON field")
        record[key] = value
    return record


def _reject_constant(_: str) -> None:
    raise ValueError("nonstandard JSON number")


def filter_readings(source: BinaryIO, output: TextIO, errors: TextIO, *,
                    max_line_bytes: int = 256) -> int:
    """Normalize valid records and return the number of rejected lines.

    LF counts toward the line limit. A final record need not end in LF.
    """
    if type(max_line_bytes) is not int or not 1 <= max_line_bytes <= 65_536:
        raise ValueError("max_line_bytes must be from 1 to 65536")

    rejected = number = 0
    while line := source.readline(max_line_bytes + 1):
        number += 1
        if len(line) > max_line_bytes:
            # Drain the rest of the same record without allocating it all.
            while not line.endswith(b"\n"):
                line = source.readline(max_line_bytes + 1)
                if not line:
                    break
            rejected += 1
            print(f"line {number}: record too long", file=errors)
            continue
        try:
            value = json.loads(line.decode("utf-8"), object_pairs_hook=_unique_fields,
                               parse_constant=_reject_constant)
            if not isinstance(value, dict) or type(value.get("temp_mc")) is not int:
                raise ValueError("bad record")
            reading = value["temp_mc"]
            if not -55_000 <= reading <= 150_000:
                raise ValueError("bad reading")
        except (UnicodeDecodeError, ValueError, RecursionError):
            rejected += 1
            print(f"line {number}: invalid reading", file=errors)
            continue
        print(json.dumps({"temp_mc": reading}, separators=(",", ":")), file=output)

    return rejected


def main() -> None:
    source = io.BytesIO(b'{"temp_mc":21500}\nnot-json\n{"temp_mc":21750}')
    output, errors = io.StringIO(), io.StringIO()
    dropped = filter_readings(source, output, errors)
    print("Data channel:")
    print(output.getvalue(), end="")
    print("Diagnostic channel:")
    print(errors.getvalue(), end="")
    print(f"Rejected records: {dropped}")


if __name__ == "__main__":
    main()
