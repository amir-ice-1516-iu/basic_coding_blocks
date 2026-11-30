/* Parse/validate settings first, then pass an immutable runtime view. */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

struct settings { unsigned period_ms; unsigned deadline_ms; unsigned failure_limit; };
bool settings_valid(const struct settings *s)
{
    return s && s->period_ms >= 10U && s->period_ms <= 60000U &&
           s->deadline_ms > 0U && s->deadline_ms <= s->period_ms &&
           s->failure_limit > 0U && s->failure_limit <= 16U;
}
int main(void)
{
    const struct settings invalid = {100, 110, 3};
    const struct settings accepted = {100, 80, 3};
    assert(!settings_valid(&invalid));
    assert(settings_valid(&accepted));
    printf("configured period=%u ms deadline=%u ms\n", accepted.period_ms, accepted.deadline_ms);
}
