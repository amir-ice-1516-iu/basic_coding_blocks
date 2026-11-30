# 24 · Hashes, shared-key authentication and signatures

![The program hashes a local byte stream or checks the authentication tag of an exact message.](lab/flow.svg)

Flow: Read exact bytes | Hash or compute MAC | Compare trusted tag | Accept or reject

**What you learn.** SHA-256 identifies bytes by digest, but only detects substitution when the reference digest comes from a trusted channel. HMAC adds a shared secret: participants that can verify can also create valid tags. A **digital signature** instead uses a private signing key and a public verification key. This distinction matters for firmware updates: a verifier can hold a public key without being able to sign updates.

## Run from this folder

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

The offline demo prints the SHA-256 of `abc`, then `valid tag: True` and `tampered: False`.

## Copy into a project

Copy `lab/block.py` after reviewing the repository licence. `sha256_hex(source)` hashes from the binary stream's current position to EOF in chunks. `tag_hex(key, payload)` authenticates exact bytes, with a fixed protocol prefix; `tag_matches` verifies using a constant-time comparison of the tags and rejects malformed hex. The demo key is public test data. A real integration needs independently generated and managed keys, not a key committed in source. A short key raises `ValueError`.

**Limits.** HMAC is not a signature or encryption and does not stop replay. Authenticate a well-defined version, record ID or counter with the data and enforce its replay policy. Use a maintained signing library/tool and a trusted distribution path for verification keys. For updates, also enforce version and rollback rules; verifying bytes alone is not approval to install them.

## Optional: see a real signature verify

This offline exercise needs OpenSSL 3 and a POSIX shell. It uses only throwaway files and a test key in a temporary directory; do not use this as a production key-management workflow.

```sh
(
  set -eu
  umask 077
  temp_dir="$(mktemp -d)"
  trap 'rm -rf "$temp_dir"' EXIT
  cd "$temp_dir"
  printf '%s' 'synthetic firmware manifest' > manifest.txt
  openssl genpkey -algorithm ED25519 -out test-only-private.pem
  openssl pkey -in test-only-private.pem -pubout -out test-public.pem
  openssl pkeyutl -sign -inkey test-only-private.pem -rawin -in manifest.txt -out manifest.sig
  openssl pkeyutl -verify -pubin -inkey test-public.pem -rawin -in manifest.txt -sigfile manifest.sig
)
```

**Try it.** Save the signature, append a character to the manifest, and rerun only the verification command. Verification should now fail.
