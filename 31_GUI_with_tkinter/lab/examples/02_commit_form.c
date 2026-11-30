/* Validate on apply; erroneous input never mutates the committed setting. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
static int apply_interval(int *committed, const char *draft)
{
    int new_value = interval_seconds(draft);
    if (new_value > 0) { *committed = new_value; }
    return new_value;
}
int main(void)
{
    int seconds = 10;
    assert(apply_interval(&seconds, "50ms") < 0 && seconds == 10);
    assert(apply_interval(&seconds, "60") == 60 && seconds == 60);
    printf("Committed interval: %d s\n", seconds);
    return 0;
}
