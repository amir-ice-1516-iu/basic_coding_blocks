#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdio.h>

#include "block.h"

int main(void)
{
    uint32_t ids[2];
    cb_recent_events recent;
    assert(!cb_recent_init(&recent, ids, 0));
    assert(cb_recent_observe(&recent, 1) == CB_EVENT_INVALID);
    assert(!cb_recent_init(&recent, NULL, 1));
    assert(cb_recent_observe(NULL, 1) == CB_EVENT_INVALID);
    assert(cb_recent_init(&recent, ids, 2));
    assert(cb_recent_observe(&recent, 0) == CB_EVENT_NEW);
    assert(cb_recent_observe(&recent, UINT32_MAX) == CB_EVENT_NEW);
    assert(cb_recent_observe(&recent, 0) == CB_EVENT_REPEAT);
    assert(ids[0] == UINT32_MAX && ids[1] == 0);
    assert(cb_recent_observe(&recent, 77) == CB_EVENT_NEW);
    assert(ids[0] == 0 && ids[1] == 77 && recent.count == 2);
    assert(cb_recent_observe(&recent, UINT32_MAX) == CB_EVENT_NEW);
    assert(cb_recent_init(&recent, ids, 1));
    assert(cb_recent_observe(&recent, 0) == CB_EVENT_NEW);
    assert(cb_recent_observe(&recent, 0) == CB_EVENT_REPEAT);
    assert(cb_recent_observe(&recent, 1) == CB_EVENT_NEW);
    assert(cb_recent_observe(&recent, 0) == CB_EVENT_NEW);
    puts("bounded LRU contracts passed");
    return 0;
}
