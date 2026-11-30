#include "block.h"

#include <string.h>

bool cb_recent_init(cb_recent_events *recent, uint32_t *storage, size_t capacity)
{
    if (!recent) return false;
    *recent = (cb_recent_events){0};
    if (!storage || capacity == 0 || capacity > SIZE_MAX / sizeof(*storage))
        return false;
    recent->ids = storage;
    recent->capacity = capacity;
    return true;
}

enum cb_event_result cb_recent_observe(cb_recent_events *recent, uint32_t id)
{
    if (!recent || !recent->ids || recent->capacity == 0 ||
        recent->count > recent->capacity)
        return CB_EVENT_INVALID;

    size_t index = 0;
    while (index < recent->count && recent->ids[index] != id) ++index;
    if (index < recent->count || recent->count == recent->capacity) {
        bool repeat = index < recent->count;
        if (!repeat) index = 0;      /* New ID; drop oldest. */
        size_t following = recent->count - index - 1;
        if (following != 0)
            memmove(&recent->ids[index], &recent->ids[index + 1],
                    following * sizeof(id));
        recent->ids[recent->count - 1] = id;
        return repeat ? CB_EVENT_REPEAT : CB_EVENT_NEW;
    }
    recent->ids[recent->count++] = id;
    return CB_EVENT_NEW;
}
