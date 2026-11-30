"""Frame binary UART/TCP chunks into LF- or CRLF-terminated byte lines."""


class LineFramer:
    """Bound partial-line memory; discard oversized lines through the next LF.

    Limit counts bytes before LF, including a CR if present. Empty lines are
    returned. This class performs no I/O and is not shared across threads.
    """

    def __init__(self, max_line_bytes: int = 256) -> None:
        if type(max_line_bytes) is not int or max_line_bytes < 1:
            raise ValueError("max_line_bytes must be a positive integer")
        self._limit = max_line_bytes
        self._pending = bytearray()
        self._discarding = False
        self.dropped_lines = 0

    def feed(self, chunk: bytes) -> list[bytes]:
        """Return complete lines in order; a trailing fragment waits for LF."""
        lines = []
        for octet in chunk:
            if octet == 10:
                if not self._discarding:
                    lines.append(bytes(self._pending).removesuffix(b"\r"))
                self.reset()
            elif not self._discarding:
                if len(self._pending) == self._limit:
                    self._pending.clear()
                    self._discarding = True
                    self.dropped_lines += 1
                else:
                    self._pending.append(octet)
        return lines

    def reset(self) -> None:
        """Drop unfinished bytes on disconnect; keep lifetime drop count."""
        self._pending.clear()
        self._discarding = False
