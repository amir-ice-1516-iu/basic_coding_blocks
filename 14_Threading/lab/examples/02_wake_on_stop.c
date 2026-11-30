/* Condition variables wake a sleeping worker immediately on shutdown. */
#include <assert.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>

struct service { pthread_mutex_t lock; pthread_cond_t changed; bool stop; };

static void *service_main(void *context)
{
    struct service *s = context;
    assert(pthread_mutex_lock(&s->lock) == 0);
    while (!s->stop) assert(pthread_cond_wait(&s->changed, &s->lock) == 0);
    assert(pthread_mutex_unlock(&s->lock) == 0);
    return NULL;
}

int main(void)
{
    struct service s = {PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, false};
    pthread_t thread;
    assert(pthread_create(&thread, NULL, service_main, &s) == 0);
    assert(pthread_mutex_lock(&s.lock) == 0);
    s.stop = true;
    assert(pthread_cond_signal(&s.changed) == 0);
    assert(pthread_mutex_unlock(&s.lock) == 0);
    assert(pthread_join(thread, NULL) == 0);
    assert(pthread_cond_destroy(&s.changed) == 0 && pthread_mutex_destroy(&s.lock) == 0);
    puts("sleeping worker wakes on cooperative stop");
}
