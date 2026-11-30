/* Prefer an explicit tag when a fixed set of variant layouts is enough. */
#include <assert.h>
#include <errno.h>
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>

enum event_type { EVENT_SAMPLE, EVENT_OVERFLOW };
struct event {
    enum event_type type;
    union { int sample; unsigned dropped; } data;
};

int event_format(const struct event *event, char *out, size_t capacity)
{
    if (!event || !out || capacity == 0) return EINVAL;
    char scratch[sizeof(unsigned) * CHAR_BIT + 10U];
    int count;
    switch (event->type) {
    case EVENT_SAMPLE: count = snprintf(scratch, sizeof scratch, "value=%d", event->data.sample); break;
    case EVENT_OVERFLOW: count = snprintf(scratch, sizeof scratch, "dropped=%u", event->data.dropped); break;
    default: return EINVAL;
    }
    if (count < 0 || (size_t)count >= sizeof scratch) return EIO;
    if ((size_t)count >= capacity) return ENOSPC;
    memcpy(out, scratch, (size_t)count + 1U);
    return 0;
}

int main(void)
{
    char out[24];
    const struct event sample = {.type = EVENT_SAMPLE, .data.sample = 42};
    assert(event_format(&sample, out, 2) == ENOSPC);
    assert(event_format(&sample, out, sizeof out) == 0);
    puts(out);
    const struct event overflow = {.type = EVENT_OVERFLOW, .data.dropped = 3};
    assert(event_format(&overflow, out, sizeof out) == 0);
    puts(out);
}
