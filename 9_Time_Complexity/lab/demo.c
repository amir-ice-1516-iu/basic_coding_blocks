#include "block.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    const struct cb_sample rows[] = {{100, 18}, {200, 19}, {200, 20}, {300, 21}};
    struct cb_time_index index;
    struct cb_span match;
    if (!cb_index_init(&index, rows, sizeof(rows) / sizeof(rows[0])) ||
        !cb_index_range(&index, 150, 300, &match)) return 1;
    for (size_t i = match.begin; i < match.end; ++i)
        printf("%" PRIu64 " ms: %" PRId32 "\n", rows[i].timestamp_ms, rows[i].value);
    return 0;
}
