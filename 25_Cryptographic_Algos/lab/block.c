#include "block.h"
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <string.h>

enum { version = 1, salt_size = 16, digest_size = 32, digest_offset = 17 };
_Static_assert(digest_offset + digest_size == C_BLOCKS_PASSWORD_RECORD_SIZE,
               "record layout mismatch");

static int valid_password(const void *password, size_t length)
{
    return password != NULL && length >= 1u && length <= 1024u;
}

static int derive(const void *password, size_t length, const unsigned char *salt,
                  unsigned char *digest)
{
    return EVP_PBE_scrypt(password, length, salt, salt_size,
                          32768u, 8u, 3u, 64u * 1024u * 1024u,
                          digest, digest_size);
}

int password_record(const void *password, size_t length,
                    unsigned char out[C_BLOCKS_PASSWORD_RECORD_SIZE])
{
    unsigned char record[C_BLOCKS_PASSWORD_RECORD_SIZE] = {version};
    int ok;
    if (out == NULL || !valid_password(password, length)) {
        return 0;
    }
    ok = RAND_bytes(record + 1, salt_size) == 1 &&
         derive(password, length, record + 1, record + digest_offset) == 1;
    if (ok != 0) {
        memcpy(out, record, sizeof record);
    }
    OPENSSL_cleanse(record, sizeof record);
    return ok;
}

password_result password_check(const void *password, size_t length,
                               const unsigned char *record, size_t record_length)
{
    unsigned char actual[digest_size];
    password_result status;
    if (!valid_password(password, length) || record == NULL ||
        record_length != C_BLOCKS_PASSWORD_RECORD_SIZE || record[0] != version) {
        return PASSWORD_NO_MATCH;
    }
    if (derive(password, length, record + 1, actual) != 1) {
        status = PASSWORD_ERROR;
    } else {
        status = CRYPTO_memcmp(actual, record + digest_offset, digest_size) == 0
                 ? PASSWORD_MATCH : PASSWORD_NO_MATCH;
    }
    OPENSSL_cleanse(actual, sizeof actual);
    return status;
}
