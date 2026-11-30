/* Explicit control-plane metadata wins over free text. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
enum event_mode { LIVE, SELF_TEST, RESOLVED };
static enum triage_tag route(enum event_mode mode, const char *message)
{
    if (mode == SELF_TEST || mode == RESOLVED) { return TRIAGE_ROUTINE; }
    if (mode != LIVE || !message) { return TRIAGE_INVALID; }
    return triage_ascii(message, strlen(message));
}
int main(void)
{
    const char line[] = "overheat";
    assert(route(LIVE, line) == TRIAGE_THERMAL);
    assert(route(RESOLVED, line) == TRIAGE_ROUTINE);
    assert(route(SELF_TEST, line) == TRIAGE_ROUTINE);
    assert(route(LIVE, NULL) == TRIAGE_INVALID);
    printf("Event type overrides raw text: %s\n", triage_label(route(SELF_TEST, line)));
    return 0;
}
