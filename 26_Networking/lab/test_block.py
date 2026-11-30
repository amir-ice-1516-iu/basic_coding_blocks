import unittest

from block import compile_routes, select_route


class RoutingTests(unittest.TestCase):
    def setUp(self):
        self.table = compile_routes([
            ("192.0.2.0/24", "lab"), ("0.0.0.0/0", "default"),
            ("192.0.2.64/26", "meter"), ("2001:db8::/32", "v6"),
        ])

    def test_most_specific_boundary_addresses(self):
        for host, expected in [
            ("192.0.2.63", "lab"), ("192.0.2.64", "meter"),
            ("192.0.2.127", "meter"), ("192.0.2.128", "lab"),
        ]:
            self.assertEqual(select_route(host, self.table).label, expected)

    def test_default_and_family_isolation(self):
        self.assertEqual(select_route("203.0.113.1", self.table).label, "default")
        self.assertEqual(select_route("2001:db8::1", self.table).label, "v6")
        self.assertIsNone(select_route("2001:db9::1", self.table))
        self.assertIsNone(select_route("192.0.2.70", ()))

    def test_invalid_configs_and_input(self):
        for rows in (
            [("192.0.2.3/24", "host bits")], [("192.0.2.5", "missing prefix")],
            [("192.0.2.0/35", "bad prefix")], [("192.0.2.0/24", "")],
            [("192.0.2.0/24", "one"), ("192.0.2.0/24", "two")],
        ):
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                compile_routes(rows)
        with self.assertRaises(ValueError):
            select_route("not an address", self.table)


if __name__ == "__main__":
    unittest.main()
