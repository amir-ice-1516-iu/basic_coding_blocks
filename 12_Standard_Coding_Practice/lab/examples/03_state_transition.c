/* Make state transitions explicit and reject invalid events. */
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum state { ST_OFFLINE, ST_CONNECTING, ST_READY, ST_COUNT };
enum event { EV_START, EV_LINK_UP, EV_LINK_DOWN, EV_COUNT };
struct step { bool allowed; enum state next; };
static const struct step transitions[ST_COUNT][EV_COUNT] = {
    [ST_OFFLINE][EV_START] = {true, ST_CONNECTING},
    [ST_CONNECTING][EV_LINK_UP] = {true, ST_READY},
    [ST_CONNECTING][EV_LINK_DOWN] = {true, ST_OFFLINE},
    [ST_READY][EV_LINK_DOWN] = {true, ST_OFFLINE},
};

static bool transition(enum state *state, enum event event)
{
    if (!state || (unsigned)*state >= ST_COUNT || (unsigned)event >= EV_COUNT)
        return false;
    const struct step step = transitions[*state][event];
    if (!step.allowed) return false;
    *state = step.next;
    return true;
}

int main(void)
{
    enum state s = ST_OFFLINE;
    if (transition(&s, EV_LINK_UP) || s != ST_OFFLINE ||
        !transition(&s, EV_START) || s != ST_CONNECTING ||
        !transition(&s, EV_LINK_UP) || s != ST_READY ||
        transition(&s, (enum event)-1) || s != ST_READY ||
        !transition(&s, EV_LINK_DOWN) || s != ST_OFFLINE)
        return 1;
    puts("illegal transitions leave state intact; start, connect, disconnect are explicit");
    return 0;
}
