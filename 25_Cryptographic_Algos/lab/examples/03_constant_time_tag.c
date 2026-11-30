/* Compare fixed-length tags with a vetted constant-time primitive. */
#include <openssl/crypto.h>
#include <stdio.h>

int main(void)
{
    const unsigned char stored[4] = {7, 4, 9, 3};
    const unsigned char candidate[4] = {7, 4, 9, 2};
    if (CRYPTO_memcmp(stored, stored, sizeof stored) != 0 ||
        CRYPTO_memcmp(stored, candidate, sizeof stored) == 0) {
        return 1;
    }
    puts("Equal tag accepted; changed tag rejected.");
    return 0;
}
