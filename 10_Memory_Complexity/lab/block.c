#include "block.h"

bool cb_window_init(struct cb_window *window, int32_t *storage, size_t width)
{
    if (!window) return false;
    *window = (struct cb_window){0};
    if (!storage || width == 0 || (uintmax_t)width > INT32_MAX) return false;
    window->storage = storage;
    window->width = width;
    return true;
}

bool cb_window_push(struct cb_window *window, int32_t sample, struct cb_summary *out)
{
    if (!window || !out || window->width == 0) return false;
    if (window->count == window->width)
        window->sum -= window->storage[window->next];
    else
        ++window->count;
    window->storage[window->next] = sample;
    window->sum += sample;
    if (++window->next == window->width) window->next = 0;
    *out = (struct cb_summary){window->count, window->sum};
    return true;
}
