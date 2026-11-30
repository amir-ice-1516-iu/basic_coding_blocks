"""Choose the most specific matching address prefix, without sending packets."""

from dataclasses import dataclass
from ipaddress import IPv4Address, IPv4Network, IPv6Address, IPv6Network
from ipaddress import ip_address, ip_network
from collections.abc import Iterable

Address = IPv4Address | IPv6Address
Network = IPv4Network | IPv6Network


@dataclass(frozen=True)
class Route:
    network: Network
    label: str


def compile_routes(entries: Iterable[tuple[str, str]]) -> tuple[Route, ...]:
    """Validate CIDR entries, then put narrower prefixes ahead of wider ones."""
    routes = []
    seen = set()
    for cidr, label in entries:
        if not isinstance(cidr, str) or "/" not in cidr:
            raise ValueError("an explicit CIDR prefix is required")
        network = ip_network(cidr, strict=True)
        if not isinstance(label, str) or not label.strip():
            raise ValueError("a nonempty route label is required")
        if network in seen:
            raise ValueError(f"duplicate network: {network}")
        seen.add(network)
        routes.append(Route(network, label))
    return tuple(sorted(routes, key=lambda route: -route.network.prefixlen))


def select_route(address: str, routes: tuple[Route, ...]) -> Route | None:
    """Return the most-specific matching network, or None; invalid IP raises ValueError."""
    target: Address = ip_address(address)
    return next(
        (route for route in routes if target.version == route.network.version
         and target in route.network),
        None,
    )


def main() -> None:
    routes = compile_routes([
        ("0.0.0.0/0", "default"), ("192.0.2.0/24", "lab"),
        ("192.0.2.64/26", "meter subnet"), ("2001:db8::/32", "IPv6 lab"),
    ])
    for host in ("192.0.2.70", "203.0.113.8", "2001:db8::1", "2001:db9::1"):
        match = select_route(host, routes)
        print(f"{host} -> {match.label if match is not None else 'no route'}")


if __name__ == "__main__":
    main()
