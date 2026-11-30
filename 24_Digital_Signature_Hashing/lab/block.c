#include "block.h"
#include <openssl/evp.h>
#include <openssl/crypto.h>
#include <string.h>

int sha256_stream(FILE *stream, unsigned char out[SHA256_BYTES])
{
    if (stream == NULL || out == NULL)
        return -1;
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    if (ctx == NULL)
        return -1;
    int ok = EVP_DigestInit_ex(ctx, EVP_sha256(), NULL);
    unsigned char buffer[4096], digest[EVP_MAX_MD_SIZE];
    unsigned digest_size = 0;
    size_t n;
    while (ok == 1 && (n = fread(buffer, 1, sizeof buffer, stream)) != 0)
        ok = EVP_DigestUpdate(ctx, buffer, n);
    if (ok == 1 && !ferror(stream))
        ok = EVP_DigestFinal_ex(ctx, digest, &digest_size);
    else
        ok = 0;
    EVP_MD_CTX_free(ctx);
    if (ok != 1 || digest_size != SHA256_BYTES)
        return -1;
    memcpy(out, digest, SHA256_BYTES);
    return 0;
}

int sha256_bytes(const void *message, size_t size, unsigned char out[SHA256_BYTES])
{
    if (out == NULL || (message == NULL && size != 0))
        return -1;
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned digest_size = 0;
    if (EVP_Digest(message != NULL ? message : "", size, digest, &digest_size,
                   EVP_sha256(), NULL) != 1 || digest_size != SHA256_BYTES)
        return -1;
    memcpy(out, digest, SHA256_BYTES);
    return 0;
}

static int hex_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

int sha256_matches_hex(const unsigned char digest[SHA256_BYTES], const char *hex)
{
    unsigned char expected[SHA256_BYTES];
    if (digest == NULL || hex == NULL)
        return 0;
    for (size_t i = 0; i < SHA256_BYTES; ++i) {
        const int hi = hex_digit((unsigned char)*hex);
        if (hi < 0)
            return 0;
        ++hex;
        const int lo = hex_digit((unsigned char)*hex);
        if (lo < 0)
            return 0;
        ++hex;
        expected[i] = (unsigned char)(hi * 16 + lo);
    }
    return *hex == '\0' && CRYPTO_memcmp(expected, digest, SHA256_BYTES) == 0;
}

void sha256_to_hex(const unsigned char digest[SHA256_BYTES], char out[65])
{
    const char symbols[] = "0123456789abcdef";
    for (size_t i = 0; i < SHA256_BYTES; ++i) {
        out[2u * i] = symbols[digest[i] >> 4];
        out[2u * i + 1u] = symbols[digest[i] & 15u];
    }
    out[64] = '\0';
}

int ed25519_verify(const unsigned char public_key[ED25519_PUBLIC_BYTES],
                   const unsigned char *signature, size_t signature_size,
                   const unsigned char *msg, size_t message_size)
{
    if (signature_size != ED25519_SIGNATURE_BYTES)
        return 0;
    if (public_key == NULL || signature == NULL || (msg == NULL && message_size != 0))
        return -1;

    EVP_PKEY *key = EVP_PKEY_new_raw_public_key(EVP_PKEY_ED25519, NULL, public_key,
                                                ED25519_PUBLIC_BYTES);
    if (key == NULL)
        return -1;
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    int result = -1;
    if (ctx != NULL && EVP_DigestVerifyInit(ctx, NULL, NULL, NULL, key) == 1) {
        static const unsigned char empty = 0;
        result = EVP_DigestVerify(ctx, signature, signature_size,
                                  msg == NULL ? &empty : msg, message_size);
        if (result < 0)
            result = -1;
    }
    EVP_MD_CTX_free(ctx);
    EVP_PKEY_free(key);
    return result;
}
