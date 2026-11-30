/* One synthetic record with a fresh ephemeral key. Use a reviewed nonce
 * strategy when keeping a key; application code must never reuse a nonce. */
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <stdio.h>

enum { record_size = 4, nonce_size = 12, tag_size = 16 };

static int decrypt(const unsigned char *key, const unsigned char *nonce,
                   const unsigned char *cipher, unsigned char *tag,
                   unsigned char *output)
{
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    int used = 0, rest = 0;
    int ok = ctx != NULL &&
        EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, key, nonce) == 1 &&
        EVP_DecryptUpdate(ctx, output, &used, cipher, record_size) == 1 &&
        EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, tag_size, tag) == 1 &&
        EVP_DecryptFinal_ex(ctx, output + used, &rest) == 1 &&
        used + rest == record_size;
    EVP_CIPHER_CTX_free(ctx);
    if (!ok) {
        OPENSSL_cleanse(output, record_size + EVP_MAX_BLOCK_LENGTH);
    }
    return ok;
}

int main(void)
{
    const unsigned char plain[record_size] = {'o', 'k', '!', 0};
    unsigned char key[32], nonce[nonce_size], tag[tag_size];
    unsigned char ciphertext[record_size + EVP_MAX_BLOCK_LENGTH];
    unsigned char output[record_size + EVP_MAX_BLOCK_LENGTH];
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    int used = 0, rest = 0;
    int ok = ctx != NULL && RAND_bytes(key, 32) == 1 &&
        RAND_bytes(nonce, nonce_size) == 1 &&
        EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, key, nonce) == 1 &&
        EVP_EncryptUpdate(ctx, ciphertext, &used, plain, record_size) == 1 &&
        EVP_EncryptFinal_ex(ctx, ciphertext + used, &rest) == 1 &&
        used + rest == record_size &&
        EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, tag_size, tag) == 1 &&
        decrypt(key, nonce, ciphertext, tag, output) &&
        CRYPTO_memcmp(plain, output, sizeof plain) == 0;
    EVP_CIPHER_CTX_free(ctx);
    if (ok) {
        tag[0] ^= 1u;
        ok = !decrypt(key, nonce, ciphertext, tag, output);
    }
    OPENSSL_cleanse(key, sizeof key);
    OPENSSL_cleanse(output, sizeof output);
    if (ok) {
        puts("Authenticated record opened; modified tag rejected.");
    }
    return !ok;
}
