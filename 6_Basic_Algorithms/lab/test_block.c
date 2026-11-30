#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <stdio.h>

#include "block.h"

int main(void)
{
    cb_interval windows[] = {{8, 10}, {0, 4}, {2, 3}, {4, 8}, {20, 20}};
    size_t count = sizeof(windows) / sizeof(windows[0]);
    uint64_t total = 123;
    assert(cb_intervals_merge(windows, &count, &total));
    assert(count == 1 && total == 10);
    assert(windows[0].start == 0 && windows[0].end == 10);
    assert(cb_intervals_merge(NULL, &(size_t){0}, &total) && total == 0);
    cb_interval huge[] = {{20, UINT64_MAX}, {0, 17}};
    count = 2;
    assert(cb_intervals_merge(huge, &count, &total));
    assert(count == 2 && total == UINT64_MAX - 3);
    cb_interval bad[] = {{5, 9}, {2, 1}};
    count = 2;
    assert(!cb_intervals_merge(bad, &count, &total));
    assert(count == 2 && total == UINT64_MAX - 3);
    assert(bad[0].start == 5 && bad[0].end == 9 && bad[1].start == 2);
    puts("interval union contracts passed");
    return 0;
}
