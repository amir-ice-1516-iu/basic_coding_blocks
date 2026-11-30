#include "block.h"
#include <stdio.h>

int main(void)
{
    /* The digest must come from an authenticated source, not the blob server. */
    const char expected[] = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad";
    unsigned char digest[32];
    if (sha256_bytes("abc", 3, digest) != 0 || !sha256_matches_hex(digest, expected))
        return 1;
    if (sha256_bytes("abC", 3, digest) != 0 || sha256_matches_hex(digest, expected))
        return 1;
    puts("reference digest matched; modified artifact checksum rejected");
    return 0;
}
