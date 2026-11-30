# 25. Cryptographic Algorithms: store passwords with scrypt

![A password becomes a versioned scrypt record and is checked against a re-derived digest.](lab/flow.svg)

Flow: Accept bytes | Pick a random salt | Derive with scrypt | Compare digests

**When to use it:** A local management service must authenticate users without
keeping their original passwords. Store a one-way password verifier, not
encrypted or plaintext passwords. If your product already has a vetted user
authentication framework, use that instead of making a second credential store.
This lab does not contact any service or read existing credentials.

## Run

From this topic folder, use Python 3.10+ with OpenSSL scrypt support.

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expected demo:

```text
Correct input: True
Different input: False
```

## Copy / adapt

Copy [block.py](lab/block.py). Pass the complete password as bytes using a
consistent application encoding. `create_record(password)` returns a version
marker, random salt and derived digest encoded as text. Its input must be
1–1024 bytes; it raises `ValueError` otherwise. Save only the returned record.
`verify_password(password, record)` returns a boolean; malformed or unknown
records are rejected without running the KDF, and runtime KDF failures
propagate rather than silently looking like a wrong password.

The algorithm and fixed costs are explicit and versioned. The cost tuple is
one option published in [OWASP's password storage guidance](https://cheatsheetseries.owasp.org/cheatsheets/Password_Storage_Cheat_Sheet.html).
The final digest comparison uses `hmac.compare_digest`; this alone does not
make the whole login flow timing-independent. For real deployment, benchmark
memory and latency on your hardware, limit login concurrency and rate, use
generic login errors, isolate the store, and plan a successful-login rehash
when upgrading parameters. Limited-RAM MCUs should not attempt this cost profile.
Apply your separate password selection policy at enrollment. Do not log
passwords or records. This is not data encryption, key exchange, a
firmware-signature scheme, or a complete login service.

**Try it:** Make two records with the same fictional bytes; identify which
field should differ without printing either digest.
