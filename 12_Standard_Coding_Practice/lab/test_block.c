#include "block.h"
#include <assert.h>
#include <stddef.h>

struct spy { unsigned calls; bool return_value; enum cb_verdict last; };
static bool emit(void *context, enum cb_verdict verdict)
{
    struct spy *test = context;
    ++test->calls;
    test->last = verdict;
    return test->return_value;
}

int main(void)
{
    const struct cb_policy p = {500, 70000};
    assert(cb_evaluate((struct cb_reading){500, 70000}, p) == CB_ALERT);
    assert(cb_evaluate((struct cb_reading){501, 70000}, p) == CB_REVIEW);
    assert(cb_evaluate((struct cb_reading){500, 69999}, p) == CB_NO_ACTION);
    assert(cb_evaluate((struct cb_reading){500, -100001}, p) == CB_BAD_INPUT);
    struct spy test = {0, true, CB_NO_ACTION};
    enum cb_verdict result;
    assert(cb_evaluate_and_emit((struct cb_reading){500, 69999}, p, emit, &test, &result)
           == CB_DISPATCH_OK && test.calls == 0 && result == CB_NO_ACTION);
    assert(cb_evaluate_and_emit((struct cb_reading){500, 70000}, p, emit, &test, &result)
           == CB_DISPATCH_OK && test.calls == 1 && test.last == CB_ALERT);
    test.return_value = false;
    assert(cb_evaluate_and_emit((struct cb_reading){501, 70000}, p, emit, &test, &result)
           == CB_DISPATCH_FAILED && test.calls == 2 && result == CB_REVIEW);
    assert(cb_evaluate_and_emit((struct cb_reading){1, 0}, (struct cb_policy){0, 0},
                                emit, &test, NULL) == CB_DISPATCH_INVALID && test.calls == 2);
    assert(cb_evaluate_and_emit((struct cb_reading){1, 70000}, p, NULL, NULL, NULL)
           == CB_DISPATCH_INVALID);
    return 0;
}
