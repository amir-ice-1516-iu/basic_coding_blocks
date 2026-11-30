#ifndef BCB_HASH_VERIFY_H
#define BCB_HASH_VERIFY_H
#include <stddef.h>
#include <stdio.h>

#define SHA256_BYTES 32
#define ED25519_PUBLIC_BYTES 32
#define ED25519_SIGNATURE_BYTES 64

/* Hash a blocking stream from its current position. On failure returns -1
   and leaves output unchanged; SHA-256 is not an authenticity mechanism. */
int sha256_stream(FILE *stream, unsigned char out[SHA256_BYTES]);

/* Hash exactly size bytes (NULL allowed for an empty message). */
int sha256_bytes(const void *message, size_t size, unsigned char out[SHA256_BYTES]);

/* Match a raw digest to a trusted 64-character hexadecimal string. */
int sha256_matches_hex(const unsigned char digest[SHA256_BYTES], const char *hex);

/* Encode a raw digest as 64 lowercase hex characters and a trailing NUL.
   Caller must supply valid, non-overlapping buffers of the stated sizes. */
void sha256_to_hex(const unsigned char digest[SHA256_BYTES], char out[65]);

/* Return 1 for a valid Ed25519 signature, 0 for an invalid signature or
   wrong signature length, -1 for bad arguments or a library error.
   The caller supplies a trusted 32-byte raw public key. No header parsing. */
int ed25519_verify(const unsigned char public_key[ED25519_PUBLIC_BYTES],
                   const unsigned char *signature, size_t signature_size,
                   const unsigned char *msg, size_t message_size);

#endif
