#include "block.h"
#include <assert.h>
int main(void)
{
    const char raw[] = {'O', 'V', 'E', 'R', 'H', 'E', 'A', 'T'};
    assert(triage_ascii(raw, sizeof raw) == TRIAGE_THERMAL);
    assert(triage_ascii("heartbeat", 9) == TRIAGE_ROUTINE);
    assert(triage_ascii("brownout?", 9) == TRIAGE_POWER);
    assert(triage_ascii("heartbeat brownout overheat", 27) == TRIAGE_THERMAL);
    assert(triage_ascii("prebrownout", 11) == TRIAGE_UNKNOWN);
    assert(triage_ascii(NULL, 0) == TRIAGE_UNKNOWN);
    assert(triage_ascii(NULL, 1) == TRIAGE_INVALID);
    return 0;
}
