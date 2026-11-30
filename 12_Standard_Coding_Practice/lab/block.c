#include "block.h"

static bool sensor_range(int32_t milli_c)
{
    return milli_c >= -INT32_C(100000) && milli_c <= INT32_C(300000);
}

enum cb_verdict cb_evaluate(struct cb_reading reading, struct cb_policy policy)
{
    if (!sensor_range(reading.milli_c) || !sensor_range(policy.limit_milli_c) ||
        policy.max_age_ms == 0) return CB_BAD_INPUT;
    if (reading.age_ms > policy.max_age_ms) return CB_REVIEW;
    if (reading.milli_c >= policy.limit_milli_c) return CB_ALERT;
    return CB_NO_ACTION;
}

enum cb_dispatch cb_evaluate_and_emit(struct cb_reading reading, struct cb_policy policy,
                                      cb_emit emit, void *context, enum cb_verdict *verdict)
{
    enum cb_verdict result = cb_evaluate(reading, policy);
    if (verdict) *verdict = result;
    if (!emit || result == CB_BAD_INPUT) return CB_DISPATCH_INVALID;
    if (result != CB_NO_ACTION && !emit(context, result)) return CB_DISPATCH_FAILED;
    return CB_DISPATCH_OK;
}
