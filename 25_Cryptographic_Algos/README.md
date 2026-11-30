# 25. Cryptographic Algorithms: C password verifier with scrypt

![Password bytes enter a versioned scrypt record; verification derives and compares a digest.](lab/flow.svg)

**When to use it:** A local Embedded Linux management service needs to verify
user passwords without storing plaintext or copying passwords into logs. If
your product already uses a managed identity or vetted authentication framework,
use that instead of adding another credential store.

## Build and try

From this chapter on Linux or WSL, use a C11 compiler, Make, and OpenSSL
development headers/libraries with scrypt enabled. Run:

```sh
make -C lab demo test
```

The demo prints `Correct input: matches` and `Different input: rejected`.
It uses fictional bytes, never prints its random salt or digest, and makes
no network requests.

## Five runnable C examples

Run every example with `make -C lab examples`.

| # | Source | Reuse pattern |
|---|---|---|
| 01 | [Password record](lab/demo.c) | scrypt, random salt and length-aware checking |
| 02 | [Random salt](lab/examples/02_random_salt.c) | Generate bytes using OpenSSL without logging them |
| 03 | [Fixed-length tag compare](lab/examples/03_constant_time_tag.c) | Use constant-time comparison for same-size tags |
| 04 | [HKDF key separation](lab/examples/04_hkdf_key_separation.c) | Derive separate subkeys with protocol-specific context labels |
| 05 | [AES-GCM authenticated record](lab/examples/05_aes_gcm.c) | Verify a generated record and reject an altered tag |

The HKDF and AES-GCM examples generate an ephemeral key per run, do not log
secrets, and run entirely offline. To integrate these patterns, choose established
protocols and review key lifecycle, unique nonces for every record under the same
key, context/AAD, and tag validation before releasing plaintext. The four-byte
comparison fixture is not an appropriate real tag size.

## Copy / adapt

Copy [block.h](lab/block.h) and [block.c](lab/block.c) and link `-lcrypto`.
Pass explicit byte counts, excluding a C string terminator unless it is
intentionally part of the credential. `password_record` reports success with
`1` or `0` on failure; only success writes the supplied output buffer. Save the
49-byte binary record (version, random salt and derived digest) as a BLOB.
Do not pass it to `strlen`. `password_check` distinguishes a match, a malformed
record/nonmatch, and inability to perform the KDF.

The parameters are fixed per version and come from
[OWASP's scrypt options](https://cheatsheetseries.owasp.org/cheatsheets/Password_Storage_Cheat_Sheet.html).
OpenSSL generates entropy and compares fixed-length digest bytes. Benchmark
the memory and latency on your target; limit rate and concurrent attempts;
use generic login errors and a migration plan. Do not use this memory cost on
a small MCU or treat this example as a complete authentication service.
Applications must still define password policy and handle credential resets.
A password verifier is neither encryption nor a firmware signature.

**Try it:** Add a test confirming a password containing a zero byte is not
equivalent to its first byte. What would happen if a caller measured it with
`strlen`?
