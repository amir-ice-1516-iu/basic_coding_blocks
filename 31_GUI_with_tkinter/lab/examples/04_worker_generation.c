/* Discard a worker's stale completion after a newer job or window close. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
struct window_job { uint64_t generation; int open; };
static int should_render(const struct window_job *job, uint64_t completed)
{
    return job->open && job->generation == completed;
}
int main(void)
{
    struct window_job job = {2, 1};
    assert(!should_render(&job, 1) && should_render(&job, 2));
    job.open = 0;
    assert(!should_render(&job, 2));
    puts("Stale callback ignored on the UI thread");
    return 0;
}
