# 27. Network Programming: frame a byte stream safely

![An incoming chunk is accumulated into a length header and body before yielding one frame.](lab/flow.svg)

Flow: Receive bytes | Read 4-byte length | Fill bounded frame | Yield full payload

**When to use it:** A service sends binary messages through a pipe or
connected TCP stream it owns. Stream reads preserve byte order, not message
boundaries. This teaching protocol uses a four-byte big-endian length followed
by exactly that many payload bytes.

## Run

From this topic folder:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The demo feeds fictional bytes in three received chunks and prints `ready`
and `ok` on separate lines; it opens no sockets.

## Copy / adapt

Copy [block.py](lab/block.py) into both endpoints only if you control their
wire protocol. Call `encode_frame(payload, limit=4096)`, then pass incoming
bounded chunks to one `FrameDecoder(4096)` per connection. `feed(chunk)`
returns every complete payload in order; empty payloads are allowed. Use
`finish()` after stream EOF. Incomplete or oversized frames invalidate the
decoder and raise `FramingError`; close the connection rather than trying
to interpret unread bytes as a new header. Incorrect argument types raise
`TypeError`, and bad limits raise `ValueError`.

The decoder keeps at most one pending frame and does not preallocate from a
declared length. Bound recv chunks and outstanding frames, because each
returned list takes memory proportional to what arrived. Production code
still needs connection/read deadlines, authentication where appropriate,
backpressure, and a versioned payload schema. Use an existing protocol rather
than wrapping an established service in this example's custom frame.

**Try it:** Feed a valid frame one byte at a time. Confirm it appears only
after the last payload byte, then test it truncated before EOF.
