#include "block.h"
#include <assert.h>

int main(void)
{
    struct cb_trace t;
    struct cb_trace_item storage[2], out = {99, 99, CB_START};
    assert(!cb_trace_init(&t, storage, 0));
    assert(!cb_trace_push(&t, 0, CB_START));
    assert(cb_trace_init(&t, storage, 2));
    assert(!cb_trace_at(&t, 0, &out) && out.sequence == 99);
    assert(cb_trace_push(&t, 4, CB_START));
    assert(cb_trace_push(&t, 4, CB_LINK_DOWN));
    assert(!cb_trace_push(&t, 3, CB_RECOVERED) && t.discarded == 0);
    assert(!cb_trace_push(&t, 5, (enum cb_event)99));
    assert(cb_trace_push(&t, 5, CB_TIMEOUT) && t.discarded == 1);
    assert(cb_trace_push(&t, 7, CB_RECOVERED) && t.discarded == 2);
    assert(cb_trace_at(&t, 0, &out) && out.sequence == 2 && out.tick == 5);
    assert(cb_trace_at(&t, 1, &out) && out.sequence == 3 && out.event == CB_RECOVERED);
    assert(!cb_trace_at(&t, 2, &out));
    assert(cb_trace_init(&t, storage, 1));
    assert(cb_trace_push(&t, 1, CB_START) && cb_trace_push(&t, 2, CB_TIMEOUT));
    assert(cb_trace_at(&t, 0, &out) && out.sequence == 1);
    return 0;
}
