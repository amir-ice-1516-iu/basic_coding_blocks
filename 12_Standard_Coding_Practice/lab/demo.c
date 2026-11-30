#include "block.h"
#include <stdio.h>

static bool print_event(void *unused, enum cb_verdict verdict)
{
    (void)unused;
    return puts(verdict == CB_REVIEW ? "review" : "alert") >= 0;
}

int main(void)
{
    const struct cb_policy policy = {500, 70000};
    const struct cb_reading samples[] = {{100, 65000}, {100, 70000}, {501, 71000}};
    for (unsigned i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i) {
        enum cb_verdict verdict;
        if (cb_evaluate_and_emit(samples[i], policy, print_event, NULL, &verdict)
            != CB_DISPATCH_OK) return 1;
        if (verdict == CB_NO_ACTION && puts("no-action") < 0) return 1;
    }
    return 0;
}
