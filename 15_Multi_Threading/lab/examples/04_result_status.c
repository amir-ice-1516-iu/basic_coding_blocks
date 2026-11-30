/* Acceptance, execution status, and result value are three separate things. */
#include "block.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>

struct division { int numerator; int denominator; int status; int quotient; };
static void divide(void *context)
{
    struct division *job = context;
    /* Positive inputs in this teaching job avoid INT_MIN / -1 overflow. */
    if (job->numerator < 0 || job->denominator <= 0) {
        job->status = EDOM;
        return;
    }
    job->quotient = job->numerator / job->denominator;
    job->status = 0;
}
int main(void)
{
    struct division jobs[] = {{8, 2, EAGAIN, -1}, {5, 0, EAGAIN, -1}};
    struct work_pool pool;
    assert(work_pool_init(&pool, 2, 2) == 0);
    for (size_t i = 0; i < 2; ++i)
        assert(work_pool_submit(&pool, divide, &jobs[i]) == 0);
    assert(work_pool_shutdown(&pool) == 0);
    assert(jobs[0].status == 0 && jobs[0].quotient == 4);
    assert(jobs[1].status == EDOM && jobs[1].quotient == -1);
    puts("both queued; one computation reports invalid input");
}
