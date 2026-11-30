#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const unsigned char input[] = {'a', 0, 'b'};
    unsigned char first[C_BLOCKS_PASSWORD_RECORD_SIZE];
    unsigned char second[C_BLOCKS_PASSWORD_RECORD_SIZE];
    assert(password_record(input, sizeof input, first) == 1);
    assert(password_record(input, sizeof input, second) == 1);
    assert(memcmp(first + 1, second + 1, 16) != 0);
    assert(password_check(input, sizeof input, first, sizeof first) == PASSWORD_MATCH);
    assert(password_check(input, 1, first, sizeof first) == PASSWORD_NO_MATCH);
    assert(password_check(input, sizeof input, first, sizeof first - 1) == PASSWORD_NO_MATCH);
    first[0] = 0;
    assert(password_check(input, sizeof input, first, sizeof first) == PASSWORD_NO_MATCH);
    assert(password_record(NULL, 0, first) == 0);
    assert(password_record(input, 1025, first) == 0);
    assert(password_check(input, 1025, first, sizeof first) == PASSWORD_NO_MATCH);
    puts("password record tests passed");
    return 0;
}
