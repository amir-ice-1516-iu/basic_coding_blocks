# 26. Networking: choose the most specific IP network

![An address is parsed, checked against prefixes from narrowest to widest, and matched with a routing label.](lab/flow.svg)

Flow: Parse address | Filter by IP family | Try narrowest first | Return match or none

**When to use it:** An embedded gateway tags telemetry by source subnet,
or a configuration tool needs to explain which configured route would
match an address. A CIDR suffix such as `/24` states how many leading bits
describe the network. Longer matching prefixes take precedence.

## Run

From this topic folder:

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo:

```text
192.0.2.70 -> meter subnet
203.0.113.8 -> default
2001:db8::1 -> IPv6 lab
2001:db9::1 -> no route
```

## Copy / adapt

Copy [block.py](lab/block.py). At startup call `compile_routes([(cidr, label), ...])`
to validate and sort a small configuration table once. Duplicate prefixes,
invalid addresses or prefixes, unset labels, and CIDRs containing host bits
raise `ValueError`. Pass that tuple to `select_route(address, routes)`; the
result is the matching immutable `Route` or `None`. A malformed input address
raises `ValueError`. IPv4 and IPv6 are considered separately, including their
default routes.

This lab uses documentation-only example addresses and creates no sockets.
It neither changes OS routes nor implements a firewall: a claimed source
address is not identity, and route metrics/policy tables belong to the OS.
Each lookup is linear in the configured prefixes; profile or use a trie or the
kernel route interface for large tables.

**Try it:** Add a `/32` exception for an address inside the example `/26`.
Predict the labels for that exact address and for its neighbor, then add tests.
