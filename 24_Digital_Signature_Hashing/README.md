# 24 · SHA-256, HMAC, and digital signatures

![An artifact is hashed or verified against a separately trusted digest or public key](lab/flow.svg)

A digest identifies bytes, not who authorized them. With a digital signature, a verifier can hold the **public** key without the power to sign updates. HMAC uses a **shared secret**: either side can compute valid tags. Pick the mechanism based on which parties you trust to sign.

## Run from this chapter

Install OpenSSL 3 development files (`libssl-dev` on Debian/Ubuntu) if missing.

```sh
make -C lab demo test examples
```

The demo verifies a public [RFC 8032 §7.1](https://www.rfc-editor.org/rfc/rfc8032.html#section-7.1) Ed25519 test vector and rejects replacing its message. Run `make -C lab run-05_shared_key_auth` to compare with HMAC.

| Entry | Example | Why it matters |
|---|---|---|
| 01 | [Verify an Ed25519 signature](lab/demo.c) | Fail closed if a signature doesn't match the exact bytes and trust anchor |
| 02 | [Hash binary data incrementally](lab/examples/02_hash_binary_stream.c) | Include embedded zeros and handle images bigger than one buffer |
| 03 | [Check a pinned SHA-256 digest](lab/examples/03_pinned_checksum.c) | Detect mismatches against an independently trusted reference |
| 04 | [Print a raw public-key fingerprint](lab/examples/04_public_key_fingerprint.c) | Specify the key encoding and algorithm explicitly to avoid mismatching representations |
| 05 | [Verify HMAC-SHA-256](lab/examples/05_shared_key_auth.c) | Authenticate between shared-key peers without inventing a crypto primitive |

Copy `lab/block.h` and `lab/block.c`, link `-lcrypto`, and supply an authenticated public key of exactly 32 raw bytes for Ed25519. `ed25519_verify` returns 1 for valid, 0 for invalid, and −1 for misuse or library failure. Accept only 1. `sha256_stream` reads from the current file position; `sha256_bytes` hashes exact input length, including NUL if provided.

**Limits:** A checksum downloaded next to an artifact from the same untrusted source does not authenticate it. Public examples contain no trusted production keys; don't reuse demo data or the fixed HMAC key. Verification is one stage, not a complete update system. Design key rollout, authorized versions, replay and rollback policies, and verify exactly the bytes you consume. Use a maintained library rather than implementing cryptography from scratch.

**Try it:** Flip a signature byte, then verify with a different key. Both must fail.
