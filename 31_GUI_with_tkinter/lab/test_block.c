#include "block.h"
#include <assert.h>
#include <stddef.h>
int main(void)
{
    assert(interval_seconds("1") == 1);
    assert(interval_seconds("3600") == 3600);
    assert(interval_seconds("0005") == 5);
    assert(interval_seconds("0") == -2);
    assert(interval_seconds("3601") == -2);
    assert(interval_seconds("99999") == -1);
    assert(interval_seconds(" -1") == -1);
    assert(interval_seconds("1s") == -1);
    assert(interval_seconds("") == -1);
    assert(interval_seconds(NULL) == -1);
    return 0;
}
