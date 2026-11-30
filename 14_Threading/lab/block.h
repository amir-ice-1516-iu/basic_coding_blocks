#ifndef EB_STOP_WORKER_H
#define EB_STOP_WORKER_H
#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>

typedef int (*stop_worker_fn)(const atomic_bool *stop, void *context);

struct stop_worker {
    pthread_t thread;
    atomic_bool stop;
    stop_worker_fn job;
    void *context;
    int result;
    bool running;
};

/* Initialize the struct to {0}. One owner serializes start and join.
 * The stop flag may be set by the owner while the job is running.
 * Keep the struct and context alive until a successful join. Do not copy. */
int stop_worker_start(struct stop_worker *worker, stop_worker_fn job, void *context);
void stop_worker_request(struct stop_worker *worker);
/* Return a positive POSIX thread error; on success store the job's int result. */
int stop_worker_join(struct stop_worker *worker, int *result);

#endif
