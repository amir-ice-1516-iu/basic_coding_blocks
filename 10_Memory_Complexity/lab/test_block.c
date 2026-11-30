#include "block.h"
#include <assert.h>

int main(void)
{
    int32_t buf[3];
    const int32_t samples[] = {INT32_MIN, INT32_MIN, INT32_MIN, INT32_MAX, -3, 15};
    struct cb_window w;
    struct cb_summary result;
    assert(!cb_window_init(&w, buf, 0));
    assert(!cb_window_push(&w, 1, &result));
    assert(!cb_window_init(&w, NULL, 3));
    assert(cb_window_init(&w, buf, 3));
    for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i) {
        size_t start = i < 3 ? 0 : i - 2;
        int64_t expected = 0;
        for (size_t j = start; j <= i; ++j) expected += samples[j];
        assert(cb_window_push(&w, samples[i], &result));
        assert(result.count == i - start + 1 && result.sum == expected);
    }
    assert(cb_window_init(&w, buf, 1));
    assert(cb_window_push(&w, -3, &result) && result.sum == -3);
    assert(cb_window_push(&w, 4, &result) && result.sum == 4 && result.count == 1);
    assert(!cb_window_push(&w, 5, NULL));
    return 0;
}
