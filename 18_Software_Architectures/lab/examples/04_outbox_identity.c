/* Idempotence needs a stable event identifier and a duplicate policy.
 * Real persistence must make uniqueness and record creation atomic. */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

enum enqueue { ENQUEUED, IDENTICAL_RETRY, CONFLICT, FULL, INVALID };
struct record { unsigned id; int value; };
struct outbox { struct record items[2]; size_t length; };
enum enqueue enqueue_once(struct outbox *box, unsigned id, int value)
{
    if (!box || id == 0) return INVALID;
    for (size_t i = 0; i < box->length; ++i) {
        if (box->items[i].id == id)
            return box->items[i].value == value ? IDENTICAL_RETRY : CONFLICT;
    }
    if (box->length == sizeof box->items / sizeof box->items[0]) return FULL;
    box->items[box->length++] = (struct record){id, value};
    return ENQUEUED;
}
int main(void)
{
    struct outbox box = {0};
    assert(enqueue_once(&box, 1, 42) == ENQUEUED);
    assert(enqueue_once(&box, 1, 42) == IDENTICAL_RETRY);
    assert(enqueue_once(&box, 1, 99) == CONFLICT);
    assert(enqueue_once(&box, 2, 13) == ENQUEUED);
    assert(enqueue_once(&box, 3, 25) == FULL);
    assert(enqueue_once(&box, 1, 42) == IDENTICAL_RETRY);
    puts("identical retry accepted without a second record; conflicts rejected");
}
