#include "block.h"
#include <errno.h>

int stock_init(struct stock *s, size_t free_units)
{
    if (s == NULL) return EINVAL;
    s->free_units = free_units;
    return pthread_mutex_init(&s->lock, NULL);
}

int stock_destroy(struct stock *s)
{
    return s == NULL ? EINVAL : pthread_mutex_destroy(&s->lock);
}

int stock_take(struct stock *s, size_t units, bool *accepted)
{
    if (s == NULL || accepted == NULL || units == 0) return EINVAL;
    int rc = pthread_mutex_lock(&s->lock);
    if (rc != 0) return rc;
    *accepted = units <= s->free_units;
    if (*accepted) s->free_units -= units;
    return pthread_mutex_unlock(&s->lock);
}

int stock_remaining(struct stock *s, size_t *out_units)
{
    if (s == NULL || out_units == NULL) return EINVAL;
    int rc = pthread_mutex_lock(&s->lock);
    if (rc != 0) return rc;
    *out_units = s->free_units;
    return pthread_mutex_unlock(&s->lock);
}
