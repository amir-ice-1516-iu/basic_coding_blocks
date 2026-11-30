/* A cache reader can defer when an optional result would block a hot path. */
#include <assert.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>

struct cache { pthread_mutex_t lock; int value; };
int read_if_ready(struct cache *c, int *value)
{
    int rc = pthread_mutex_trylock(&c->lock);
    if (rc != 0) return rc; /* EBUSY: preserve caller's previous value. */
    *value = c->value;
    return pthread_mutex_unlock(&c->lock);
}
struct read_result { struct cache *cache; int rc, value; };
static void *reader(void *context)
{
    struct read_result *r = context;
    r->rc = read_if_ready(r->cache, &r->value);
    return NULL;
}
int main(void)
{
    struct cache cache = {PTHREAD_MUTEX_INITIALIZER, 51};
    struct read_result result = {&cache, 0, -1};
    assert(pthread_mutex_lock(&cache.lock) == 0);
    pthread_t t;
    assert(pthread_create(&t, NULL, reader, &result) == 0);
    assert(pthread_join(t, NULL) == 0 && result.rc == EBUSY && result.value == -1);
    assert(pthread_mutex_unlock(&cache.lock) == 0);
    assert(read_if_ready(&cache, &result.value) == 0 && result.value == 51);
    assert(pthread_mutex_destroy(&cache.lock) == 0);
    puts("busy read deferred, later read succeeded");
}
