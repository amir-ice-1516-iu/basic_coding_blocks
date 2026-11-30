#include "block.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    int state = 0;
    assert(alarm_step(state, 1, 77000, 75000, 80000, &state) == PRESENTER_OK && !state);
    assert(alarm_step(state, 1, 80000, 75000, 80000, &state) == PRESENTER_OK && state);
    assert(alarm_step(state, 1, 75000, 75000, 80000, &state) == PRESENTER_OK && state);
    assert(alarm_step(state, 0, 74000, 75000, 80000, &state) == PRESENTER_BAD_SAMPLE && state);
    assert(alarm_step(state, 1, INT32_MAX, 75000, 80000, &state) == PRESENTER_BAD_SAMPLE && state);
    assert(alarm_step(state, 1, 74999, 75000, 80000, &state) == PRESENTER_OK && !state);
    state = 2;
    assert(alarm_step(0, 1, 72000, 80000, 80000, &state) == PRESENTER_BAD_CONFIG && state == 2);
    assert(alarm_step(0, 1, 72000, 75000, 80000, NULL) == PRESENTER_BAD_CONFIG);
    puts("C presenter tests passed");
    return 0;
}
