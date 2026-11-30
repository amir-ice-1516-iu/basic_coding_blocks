# 26. Networking: longest-prefix matching in C

![Parse the address, keep the same family, compare prefix lengths, and return a route.](lab/flow.svg)

**When to use it:** A gateway tags records by source subnet or an offline
configuration checker explains which configured prefix an address matches.
CIDR uses a slash followed by the count of network bits; a larger prefix
length describes a more specific network.

## Build and try

From this chapter on Linux or WSL, run:

```sh
make -C lab demo test
```

The demo prints:

```text
192.0.2.70 -> meter subnet
203.0.113.8 -> default
2001:db8::1 -> IPv6 lab
2001:db9::1 -> no route
```

## Five runnable C examples

Run every example with `make -C lab examples`.

| # | Source | Reuse pattern |
|---|---|---|
| 01 | [Longest-prefix match](lab/demo.c) | Choose the most-specific matching configured route |
| 02 | [Canonical IP display](lab/examples/02_ip_canonical.c) | Convert literal address text to bytes and back |
| 03 | [Loopback classification](lab/examples/03_loopback_classification.c) | Recognize IPv4 and IPv6 loopback literals |
| 04 | [Subnet capacity](lab/examples/04_subnet_capacity.c) | Calculate IPv4 address counts without overflowing at /0 |
| 05 | [Endpoint labels](lab/examples/05_endpoint_labels.c) | Format address and port while distinguishing IPv6 colons |

All examples are offline. The loopback classifier deliberately does not resolve
names or apply a trust policy. It does not classify IPv4-mapped IPv6 addresses as
IPv4.

## Copy / adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c) into a POSIX user-space
project. `prefix_parse` converts a CIDR string into a binary entry using
[`inet_pton`](https://www.man7.org/linux/man-pages/man3/inet_pton.3.html);
it rejects nonzero host bits, invalid prefix widths and missing suffixes,
without writing the output on error. Pass an array of valid entries and its
length to `prefix_select`. The result is the best zero-based index, the
table length for no match, or `-1` for invalid input. Equal-prefix matches
keep the first configured entry. Check the return before indexing.

Everything stays offline; this code opens no socket and does not read or
change the OS route table. A source address is not proof of identity.
This linear scan is for small tables and does not implement metrics, routing
policy, scoped IPv6 address resolution, or a firewall.

**Try it:** Add a `192.0.2.70/32` entry and test that it wins over the `/26`
only for the exact address.
