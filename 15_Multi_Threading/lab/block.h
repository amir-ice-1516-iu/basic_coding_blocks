#ifndef EB_WORK_POOL_H
#define EB_WORK_POOL_H

#include <stdbool.h>
#include <stddef.h>
#include <pthread.h>

enum { WORK_POOL_THREADS = 4, WORK_POOL_QUEUE = 8 };
typedef void (*work_fn)(void *context);
struct work_item { work_fn fn; void *context; };

struct work_pool {
    pthread_mutex_t lock;
    pthread_cond_t ready;
    pthread_t threads[WORK_POOL_THREADS];
    struct work_item queue[WORK_POOL_QUEUE];
    size_t thread_count, capacity, head, pending;
    bool closing;
};

/* After successful init, do not copy or move the pool until shutdown.
 * Submitters may race Submit with Submit; owner stops all submitters first,
 * then performs shutdown once. Callbacks must return in finite time. */
int work_pool_init(struct work_pool *p, size_t workers, size_t capacity);
/* EAGAIN means backpressure: no job was accepted. Context is borrowed
 * until the job returns (or until shutdown), not copied or freed here. */
int work_pool_submit(struct work_pool *p, work_fn fn, void *context);
/* Drain accepted jobs, join workers and release synchronization objects. */
int work_pool_shutdown(struct work_pool *p);

#endif
