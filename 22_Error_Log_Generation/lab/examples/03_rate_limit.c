#include "block.h"
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

struct log_gate { bool started; uint64_t last; unsigned suppressed; };

/* Monotonic units. Report the suppressed count when the gate opens. */
static bool should_log(struct log_gate *g, uint64_t now, uint64_t min_gap,
                       unsigned *suppressed)
{
    if (g->started && (now < g->last || now - g->last < min_gap)) {
        if (g->suppressed < 1000)
            ++g->suppressed;
        return false;
    }
    *suppressed = g->suppressed;
    *g = (struct log_gate){true, now, 0};
    return true;
}

int main(void)
{
    struct log_gate gate = {0};
    unsigned total = 0, recovered = 0;
    for (uint64_t now = 0; now <= 5; ++now) {
        unsigned suppressed;
        if (should_log(&gate, now, 5, &suppressed)) {
            if (log_write(stdout, LOG_SAMPLE_TIMEOUT, "meter_sim", 1, 1767225600) != 0)
                return 1;
            printf("at tick %" PRIu64 ": %u repeats suppressed\n", now, suppressed);
            ++total;
            recovered += suppressed;
        }
    }
    return total != 2 || recovered != 4;
}
