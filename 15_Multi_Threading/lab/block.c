#include "block.h"
#include <errno.h>

/* The mutex and condition variable are valid throughout worker lifetime.
 * Failures from misuse/cancellation are outside the documented contract. */
static void *work_loop(void *context)
{
    struct work_pool *p = context;
    for (;;) {
        (void)pthread_mutex_lock(&p->lock);
        while (p->pending == 0 && !p->closing)
            (void)pthread_cond_wait(&p->ready, &p->lock);
        if (p->pending == 0) {
            (void)pthread_mutex_unlock(&p->lock);
            return NULL;
        }
        struct work_item item = p->queue[p->head];
        p->head = (p->head + 1) % p->capacity;
        --p->pending;
        (void)pthread_mutex_unlock(&p->lock);
        item.fn(item.context);
    }
}

int work_pool_init(struct work_pool *p, size_t workers, size_t capacity)
{
    if (p == NULL || workers == 0 || workers > WORK_POOL_THREADS ||
        capacity == 0 || capacity > WORK_POOL_QUEUE)
        return EINVAL;

    int rc = pthread_mutex_init(&p->lock, NULL);
    if (rc != 0) return rc;
    rc = pthread_cond_init(&p->ready, NULL);
    if (rc != 0) {
        (void)pthread_mutex_destroy(&p->lock);
        return rc;
    }
    p->thread_count = p->head = p->pending = 0;
    p->capacity = capacity;
    p->closing = false;
    while (p->thread_count < workers) {
        rc = pthread_create(&p->threads[p->thread_count], NULL, work_loop, p);
        if (rc != 0) {
            (void)work_pool_shutdown(p);
            return rc;
        }
        ++p->thread_count;
    }
    return 0;
}

int work_pool_submit(struct work_pool *p, work_fn fn, void *context)
{
    if (p == NULL || fn == NULL) return EINVAL;
    int rc = pthread_mutex_lock(&p->lock);
    if (rc != 0) return rc;
    if (p->closing) rc = ECANCELED;
    else if (p->pending == p->capacity) rc = EAGAIN;
    else {
        size_t tail = (p->head + p->pending) % p->capacity;
        p->queue[tail] = (struct work_item){fn, context};
        ++p->pending;
        (void)pthread_cond_signal(&p->ready);
    }
    (void)pthread_mutex_unlock(&p->lock);
    return rc;
}

int work_pool_shutdown(struct work_pool *p)
{
    if (p == NULL) return EINVAL;
    int rc = pthread_mutex_lock(&p->lock);
    if (rc != 0) return rc;
    p->closing = true;
    (void)pthread_cond_broadcast(&p->ready);
    (void)pthread_mutex_unlock(&p->lock);
    for (size_t i = 0; i < p->thread_count; ++i) {
        rc = pthread_join(p->threads[i], NULL);
        if (rc != 0) return rc;
    }
    rc = pthread_cond_destroy(&p->ready);
    if (rc != 0) return rc;
    return pthread_mutex_destroy(&p->lock);
}
