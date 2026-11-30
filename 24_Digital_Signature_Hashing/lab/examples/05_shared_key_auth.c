#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <stdio.h>

/* OpenSSL 3; this fixed key exists only to make the local exercise repeatable. */
static int tag(const unsigned char *data, size_t size, unsigned char out[32])
{
    const unsigned char demo_key[32] = {42};
    size_t written = 0;
    return EVP_Q_mac(NULL, "HMAC", NULL, "SHA256", NULL, demo_key, sizeof demo_key,
                     data, size, out, 32, &written) != NULL && written == 32;
}
int main(void)
{
    const unsigned char payload[] = "telemetry:v1:42";
    unsigned char expected[32], candidate[32], tampered[32];
    if (!tag(payload, sizeof payload - 1, expected) ||
        !tag(payload, sizeof payload - 1, candidate) ||
        !tag((const unsigned char *)"telemetry:v1:43", sizeof payload - 1, tampered) ||
        CRYPTO_memcmp(expected, candidate, 32) != 0 ||
        CRYPTO_memcmp(expected, tampered, 32) == 0)
        return 1;
    puts("HMAC accepted original; rejected changed data; HMAC is not a signature");
    return 0;
}
