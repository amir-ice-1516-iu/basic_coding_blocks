#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

static uint64_t v4_address_count(unsigned int prefix)
{
    return prefix <= 32u ? UINT64_C(1) << (32u - prefix) : 0;
}

int main(void)
{
    if (v4_address_count(0) != UINT64_C(4294967296) ||
        v4_address_count(32) != 1u || v4_address_count(33) != 0u) {
        return 1;
    }
    printf("A /26 contains %" PRIu64 " addresses; usable hosts depend on policy.\n",
           v4_address_count(26));
    return 0;
}
