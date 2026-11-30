#include "block.h"
#include <errno.h>
#include <stddef.h>

static void *worker_main(void *context)
{
    struct stop_worker *w = context;
    w->result = w->job(&w->stop, w->context);
    return NULL;
}

int stop_worker_start(struct stop_worker *w, stop_worker_fn job, void *context)
{
    if (w == NULL || job == NULL) return EINVAL;
    if (w->running) return EBUSY;
    atomic_init(&w->stop, false);
    w->job = job;
    w->context = context;
    int rc = pthread_create(&w->thread, NULL, worker_main, w);
    if (rc == 0) w->running = true;
    return rc;
}

void stop_worker_request(struct stop_worker *w)
{
    if (w != NULL && w->running)
        atomic_store_explicit(&w->stop, true, memory_order_relaxed);
}

int stop_worker_join(struct stop_worker *w, int *result)
{
    if (w == NULL || result == NULL || !w->running) return EINVAL;
    int rc = pthread_join(w->thread, NULL);
    if (rc == 0) {
        *result = w->result;
        w->running = false;
    }
    return rc;
}
