/* Generate salts/nonces only via the platform cryptographic RNG. */
#include <openssl/rand.h>
#include <stdio.h>

int main(void)
{
    unsigned char salt[16];
    if (RAND_bytes(salt, (int)sizeof salt) != 1) {
        fputs("secure RNG unavailable\n", stderr);
        return 1;
    }
    puts("Generated a 16-byte random salt; value not logged.");
    return 0;
}
