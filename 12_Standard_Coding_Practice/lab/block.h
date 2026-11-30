#ifndef CB_SENSOR_POLICY_H
#define CB_SENSOR_POLICY_H
#include <stdbool.h>
#include <stdint.h>

struct cb_reading { uint32_t age_ms; int32_t milli_c; };
struct cb_policy { uint32_t max_age_ms; int32_t limit_milli_c; };
enum cb_verdict { CB_NO_ACTION, CB_REVIEW, CB_ALERT, CB_BAD_INPUT };
enum cb_dispatch { CB_DISPATCH_OK, CB_DISPATCH_INVALID, CB_DISPATCH_FAILED };
typedef bool (*cb_emit)(void *context, enum cb_verdict verdict);

/* Pure decision: stale readings request review rather than a current alarm. */
enum cb_verdict cb_evaluate(struct cb_reading reading, struct cb_policy policy);
/* Requires emit. Calls it once for REVIEW/ALERT, does not retry.
 * If non-null, verdict receives the computed result even on failure. */
enum cb_dispatch cb_evaluate_and_emit(struct cb_reading reading, struct cb_policy policy,
                                      cb_emit emit, void *context, enum cb_verdict *verdict);
#endif
