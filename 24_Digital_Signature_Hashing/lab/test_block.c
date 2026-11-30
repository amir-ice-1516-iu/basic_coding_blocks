#include "block.h"
#include "rfc8032_example.h"
#include <assert.h>
#include <string.h>

int main(void)
{
    unsigned char hash[32], original[32];
    assert(sha256_bytes("abc", 3, hash) == 0);
    assert(sha256_matches_hex(hash, "BA7816BF8F01CFEA414140DE5DAE2223B00361A396177A9CB410FF61F20015AD"));
    char printable[65];
    sha256_to_hex(hash, printable);
    assert(strcmp(printable, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") == 0);
    assert(!sha256_matches_hex(hash, "") && !sha256_matches_hex(hash, "x"));
    printable[0] = '1';
    assert(!sha256_matches_hex(hash, printable));
    assert(sha256_bytes(NULL, 0, hash) == 0);
    assert(sha256_matches_hex(hash, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"));
    memcpy(original, hash, sizeof hash);
    assert(sha256_bytes(NULL, 4, hash) == -1 && memcmp(original, hash, sizeof hash) == 0);
    FILE *file = tmpfile();
    assert(file != NULL);
    unsigned char bytes[8193];
    memset(bytes, 'q', sizeof bytes);
    assert(fwrite(bytes, 1, sizeof bytes, file) == sizeof bytes);
    assert(fseek(file, 3, SEEK_SET) == 0);
    assert(sha256_stream(file, hash) == 0);
    assert(sha256_bytes(bytes + 3, sizeof bytes - 3, original) == 0);
    assert(memcmp(original, hash, sizeof hash) == 0);
    assert(fclose(file) == 0);
    assert(ed25519_verify(example_public, example_signature, 64, NULL, 0) == 1);
    assert(ed25519_verify(example_public, example_signature, 63, NULL, 0) == 0);
    unsigned char tampered[64];
    memcpy(tampered, example_signature, sizeof tampered);
    tampered[4] ^= 1;
    assert(ed25519_verify(example_public, tampered, sizeof tampered, NULL, 0) == 0);
    return 0;
}
