/* Read correlated state as one locked snapshot. */
#include <assert.h>
#include <pthread.h>
#include <stdio.h>

struct measurement { int millivolts; unsigned generation; };
struct shared_meter { pthread_mutex_t lock; struct measurement latest; };
void publish(struct shared_meter *m, int mv)
{
    assert(pthread_mutex_lock(&m->lock) == 0);
    m->latest.millivolts = mv;
    ++m->latest.generation;
    assert(pthread_mutex_unlock(&m->lock) == 0);
}
struct measurement snapshot(struct shared_meter *m)
{
    assert(pthread_mutex_lock(&m->lock) == 0);
    struct measurement copy = m->latest;
    assert(pthread_mutex_unlock(&m->lock) == 0);
    return copy;
}
static void *sensor(void *context) { publish(context, 5000); return NULL; }
int main(void)
{
    struct shared_meter m = {PTHREAD_MUTEX_INITIALIZER, {3300, 0}};
    pthread_t worker;
    assert(pthread_create(&worker, NULL, sensor, &m) == 0);
    struct measurement sample = snapshot(&m);
    assert((sample.millivolts == 3300 && sample.generation == 0) ||
           (sample.millivolts == 5000 && sample.generation == 1));
    assert(pthread_join(worker, NULL) == 0 && snapshot(&m).generation == 1);
    assert(pthread_mutex_destroy(&m.lock) == 0);
    puts("value and revision represent the same publication");
}
