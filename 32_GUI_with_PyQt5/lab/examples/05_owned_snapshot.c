/* Take a bounded snapshot before the producer reuses its source buffer. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
enum { ROW_CAP = 8 };
struct model_data { int32_t reading[ROW_CAP]; size_t count; };
static int update_gui_owned(struct model_data *m, const int32_t *src, size_t count)
{
    if (count > ROW_CAP || (!src && count)) { return 0; }
    if (count) { memmove(m->reading, src, count * sizeof m->reading[0]); }
    m->count = count;
    return 1;
}
int main(void)
{
    struct model_data model = {0};
    int32_t scratch[] = {19000, 90000};
    assert(update_gui_owned(&model, scratch, 2));
    scratch[1] = 1000;
    assert(telemetry_status_at(model.reading, model.count, 1) == 2);
    assert(!update_gui_owned(&model, scratch, 9) && model.count == 2);
    assert(update_gui_owned(&model, NULL, 0));
    puts("Copied snapshot survives reuse of worker buffer");
    return 0;
}
