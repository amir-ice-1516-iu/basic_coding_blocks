"""Transport-independent framing for a stream you own: uint32 length + bytes."""

import struct

_MAX_CONFIG = 2**24
_HEADER = struct.Struct("!I")


class FramingError(ValueError):
    """A malformed, oversized, or truncated stream should be closed."""


def _validate_limit(limit: int) -> None:
    if type(limit) is not int or not 1 <= limit <= _MAX_CONFIG:
        raise ValueError("limit must be between 1 byte and 16 MiB")


def encode_frame(payload: bytes, *, limit: int = 4096) -> bytes:
    _validate_limit(limit)
    if type(payload) is not bytes:
        raise TypeError("payload must be bytes")
    if len(payload) > limit:
        raise FramingError("payload exceeds configured limit")
    return _HEADER.pack(len(payload)) + payload


class FrameDecoder:
    """Incremental decoder with one bounded pending frame; use one per stream."""

    def __init__(self, limit: int = 4096) -> None:
        _validate_limit(limit)
        self._limit = limit
        self._pending = bytearray()
        self._remaining = None
        self._closed = False

    def feed(self, chunk: bytes) -> list[bytes]:
        """Return complete frames in order. Empty frames are permitted."""
        if self._closed:
            raise FramingError("decoder already closed")
        if type(chunk) is not bytes:
            raise TypeError("chunk must be bytes")
        view = memoryview(chunk)
        frames = []
        offset = 0
        while offset < len(view):
            target = _HEADER.size if self._remaining is None else self._remaining
            count = min(target - len(self._pending), len(view) - offset)
            self._pending.extend(view[offset:offset + count])
            offset += count
            if len(self._pending) < target:
                break
            if self._remaining is None:
                (size,) = _HEADER.unpack(self._pending)
                self._pending.clear()
                if size > self._limit:
                    self._closed = True
                    raise FramingError("declared length exceeds configured limit")
                if size:
                    self._remaining = size
                else:
                    frames.append(b"")
            else:
                frames.append(bytes(self._pending))
                self._pending.clear()
                self._remaining = None
        return frames

    def finish(self) -> None:
        """Signal EOF. Partial headers or bodies are errors."""
        if self._closed:
            raise FramingError("decoder already closed")
        self._closed = True
        if self._pending or self._remaining is not None:
            raise FramingError("unexpected EOF in frame")


def main() -> None:
    wire = encode_frame(b"ready") + encode_frame(b"ok")
    decoder = FrameDecoder()
    for chunk in (wire[:2], wire[2:6], wire[6:]):
        for payload in decoder.feed(chunk):
            print(payload.decode("ascii"))
    decoder.finish()


if __name__ == "__main__":
    main()
