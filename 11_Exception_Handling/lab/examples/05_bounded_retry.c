/* Retry only explicit transient errors with a fixed budget. */
#include <stddef.h>
#include <stdio.h>

enum status { SUCCESS, TRANSIENT, PERMANENT, NO_BUDGET };
typedef enum status (*operation)(void *);

static enum status retry(operation op, void *context, unsigned attempts)
{
    if (!op || !attempts) return NO_BUDGET;
    for (;;) {
        enum status status = op(context);
        if (status != TRANSIENT || --attempts == 0) return status;
    }
}

struct scripted { unsigned calls; enum status result; };
static enum status fixed_outcome(void *context)
{
    struct scripted *s = context;
    ++s->calls;
    return s->result;
}

int main(void)
{
    struct scripted timeout = {0, TRANSIENT}, rejected = {0, PERMANENT};
    if (retry(fixed_outcome, &timeout, 0) != NO_BUDGET || timeout.calls != 0 ||
        retry(fixed_outcome, &timeout, 3) != TRANSIENT || timeout.calls != 3 ||
        retry(fixed_outcome, &rejected, 3) != PERMANENT || rejected.calls != 1)
        return 1;
    puts("exhaust a transient budget without repeating a permanent error");
    return 0;
}
