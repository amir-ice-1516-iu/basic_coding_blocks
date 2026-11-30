/* Use distinct HKDF context labels for independent keys from one secret. */
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/kdf.h>
#include <openssl/rand.h>
#include <stdio.h>
#include <string.h>

static int derive(const unsigned char key[32], const unsigned char salt[16],
                  const char *purpose, unsigned char output[32])
{
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_HKDF, NULL);
    size_t output_len = 32;
    int ok = ctx != NULL && EVP_PKEY_derive_init(ctx) == 1 &&
        EVP_PKEY_CTX_set_hkdf_md(ctx, EVP_sha256()) == 1 &&
        EVP_PKEY_CTX_set1_hkdf_salt(ctx, salt, 16) == 1 &&
        EVP_PKEY_CTX_set1_hkdf_key(ctx, key, 32) == 1 &&
        EVP_PKEY_CTX_add1_hkdf_info(ctx, (const unsigned char *)purpose,
                                    (int)strlen(purpose)) == 1 &&
        EVP_PKEY_derive(ctx, output, &output_len) == 1 && output_len == 32;
    EVP_PKEY_CTX_free(ctx);
    return ok;
}

int main(void)
{
    unsigned char root[32], salt[16], first[32], repeated[32], second[32];
    int ok = RAND_bytes(root, 32) == 1 && RAND_bytes(salt, 16) == 1 &&
        derive(root, salt, "telemetry/v1", first) &&
        derive(root, salt, "telemetry/v1", repeated) &&
        derive(root, salt, "storage/v1", second) &&
        CRYPTO_memcmp(first, repeated, sizeof first) == 0 &&
        CRYPTO_memcmp(first, second, sizeof first) != 0;
    OPENSSL_cleanse(root, sizeof root);
    OPENSSL_cleanse(first, sizeof first);
    OPENSSL_cleanse(repeated, sizeof repeated);
    OPENSSL_cleanse(second, sizeof second);
    if (ok) {
        puts("Different protocol labels derived distinct keys.");
    }
    return !ok;
}
