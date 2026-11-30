/* Make the owner responsible for one release. */
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef void (*release_fn)(void *);
struct owner { void *context; release_fn release; };

static void owner_reset(struct owner *owner)
{
    if (!owner || !owner->release) return;
    const struct owner old = *owner;
    *owner = (struct owner){0}; /* Clear before calling external code. */
    old.release(old.context);
}

struct fixture { struct owner *owner; unsigned releases; };
static void release(void *context)
{
    struct fixture *f = context;
    ++f->releases;
    owner_reset(f->owner); /* A reentrant cleanup sees no live resource. */
}

int main(void)
{
    struct owner owner;
    struct fixture test = {&owner, 0};
    owner = (struct owner){&test, release};
    owner_reset(&owner);
    owner_reset(&owner);
    if (test.releases != 1 || owner.release || owner.context) return 1;
    puts("release executes once even when cleanup re-enters");
    return 0;
}
