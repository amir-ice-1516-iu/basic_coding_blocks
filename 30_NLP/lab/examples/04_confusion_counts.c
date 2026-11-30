/* Use labeled samples to detect false positives before deploying triage. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    struct sample { const char *line; int is_critical; };
    const struct sample samples[] = {{"overheat", 1}, {"heartbeat", 0},
                                     {"thermal spike", 1}, {"overheat test", 0}};
    unsigned predicted[2][2] = {{0}};
    for (size_t i = 0; i < sizeof samples / sizeof samples[0]; ++i) {
        const char *const line = samples[i].line;
        const int output = triage_ascii(line, strlen(line)) == TRIAGE_THERMAL;
        ++predicted[samples[i].is_critical][output];
    }
    assert(predicted[0][0] == 1 && predicted[0][1] == 1);
    assert(predicted[1][0] == 1 && predicted[1][1] == 1);
    printf("TP=%u FP=%u FN=%u TN=%u\n", predicted[1][1], predicted[0][1],
           predicted[1][0], predicted[0][0]);
    return 0;
}
