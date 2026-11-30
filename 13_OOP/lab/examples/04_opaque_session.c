/* Caller-visible API uses a forward declaration; the representation is private.
 * In a product, put declarations in the header and the remainder in one .c file. */
#include <assert.h>
#include <errno.h>
#include <stdio.h>

struct session;
int session_enable(struct session *obj);
int session_disable(struct session *obj);

struct session { unsigned users; };

int session_enable(struct session *obj)
{
    if (!obj) return EINVAL;
    if (obj->users != 0U) return EBUSY;
    obj->users = 1U;
    return 0;
}

int session_disable(struct session *obj)
{
    if (!obj) return EINVAL;
    if (obj->users == 0U) return EALREADY;
    obj->users = 0U;
    return 0;
}

int main(void)
{
    /* A module could allocate its private instances from a fixed pool. */
    struct session private_instance = {0};
    struct session *const public_handle = &private_instance;
    assert(session_disable(public_handle) == EALREADY);
    assert(session_enable(public_handle) == 0);
    assert(session_enable(public_handle) == EBUSY);
    assert(session_disable(public_handle) == 0);
    puts("opaque session: transitions enforced through an API");
}
