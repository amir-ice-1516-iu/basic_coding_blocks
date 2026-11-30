/* Preallocate output slots to preserve order without serializing computation. */
#include "block.h"
#include <assert.h>
#include <stdio.h>

struct request { int input; int *slot; };
static void square(void *context)
{
    struct request *job = context;
    *job->slot = job->input * job->input;
}
int main(void)
{
    const int inputs[] = {3, 1, 2};
    int out[3] = {0};
    struct request jobs[3];
    struct work_pool p;
    assert(work_pool_init(&p, 2, 3) == 0);
    for (size_t i = 0; i < 3; ++i) {
        jobs[i] = (struct request){inputs[i], out + i};
        assert(work_pool_submit(&p, square, jobs + i) == 0);
    }
    assert(work_pool_shutdown(&p) == 0);
    assert(out[0] == 9 && out[1] == 1 && out[2] == 4);
    printf("ordered slots: %d, %d, %d\n", out[0], out[1], out[2]);
}
