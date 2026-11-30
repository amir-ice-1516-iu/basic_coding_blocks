/* Transfer a value with a mutex/condition predicate, not a shared raw flag. */
#include <assert.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>

struct mailbox { pthread_mutex_t lock; pthread_cond_t ready; bool full; int value; };

bool try_send(struct mailbox *box, int value)
{
    assert(pthread_mutex_lock(&box->lock) == 0);
    bool accepted = !box->full;
    if (accepted) {
        box->value = value;
        box->full = true;
        assert(pthread_cond_signal(&box->ready) == 0);
    }
    assert(pthread_mutex_unlock(&box->lock) == 0);
    return accepted;
}

static void *receive_once(void *context)
{
    struct mailbox *box = context;
    assert(pthread_mutex_lock(&box->lock) == 0);
    while (!box->full) assert(pthread_cond_wait(&box->ready, &box->lock) == 0);
    assert(box->value == 42);
    box->full = false;
    assert(pthread_mutex_unlock(&box->lock) == 0);
    return NULL;
}

int main(void)
{
    struct mailbox box = {PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, false, 0};
    assert(try_send(&box, 42));
    assert(!try_send(&box, 99));
    pthread_t consumer;
    assert(pthread_create(&consumer, NULL, receive_once, &box) == 0);
    assert(pthread_join(consumer, NULL) == 0 && !box.full);
    assert(pthread_cond_destroy(&box.ready) == 0 && pthread_mutex_destroy(&box.lock) == 0);
    puts("mailbox consumed 42; full mailbox refused 99");
}
