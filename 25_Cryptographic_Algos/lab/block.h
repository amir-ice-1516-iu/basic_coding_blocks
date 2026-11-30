#ifndef C_BLOCKS_PASSWORD_H
#define C_BLOCKS_PASSWORD_H
#include <stddef.h>

#define C_BLOCKS_PASSWORD_RECORD_SIZE 49u
typedef enum {
    PASSWORD_ERROR = -1,
    PASSWORD_NO_MATCH = 0,
    PASSWORD_MATCH = 1
} password_result;

/* On success, out contains a binary version/salt/digest record. */
int password_record(const void *password, size_t length,
                    unsigned char out[C_BLOCKS_PASSWORD_RECORD_SIZE]);
/* A malformed record is a nonmatch; a KDF runtime failure is an error. */
password_result password_check(const void *password, size_t length,
                               const unsigned char *record, size_t record_length);
#endif
