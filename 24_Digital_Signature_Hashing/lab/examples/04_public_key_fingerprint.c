#include "block.h"
#include "rfc8032_example.h"
#include <stdio.h>

int main(void)
{
    /* Display the exact raw Ed25519 key bytes in the agreed fingerprint format. */
    unsigned char digest[32];
    if (ed25519_verify(example_public, example_signature, sizeof example_signature, NULL, 0) != 1 ||
        sha256_bytes(example_public, sizeof example_public, digest) != 0)
        return 1;
    char hex[65];
    sha256_to_hex(digest, hex);
    printf("ed25519/raw/sha256:%s\n", hex);
    return 0;
}
