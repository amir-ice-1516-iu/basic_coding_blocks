#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <assert.h>
#include <errno.h>

enum { THREADS = 8 };
struct claim { struct stock *stock; pthread_barrier_t *gate; bool accepted; };

static void *take(void *arg)
{
    struct claim *c = arg;
    int res = pthread_barrier_wait(c->gate);
    assert(res == 0 || res == PTHREAD_BARRIER_SERIAL_THREAD);
    assert(stock_take(c->stock, 3, &c->accepted) == 0);
    return NULL;
}

int main(void)
{
    struct stock s;
    pthread_t thread[THREADS];
    struct claim claims[THREADS];
    pthread_barrier_t gate;
    assert(stock_init(&s, 13) == 0);
    bool untouched = true;
    assert(stock_take(&s, 0, &untouched) == EINVAL && untouched);
    assert(pthread_barrier_init(&gate, NULL, THREADS) == 0);
    for (int i = 0; i < THREADS; ++i) {
        claims[i] = (struct claim){&s, &gate, false};
        assert(pthread_create(&thread[i], NULL, take, &claims[i]) == 0);
    }
    unsigned winners = 0;
    for (int i = 0; i < THREADS; ++i) {
        assert(pthread_join(thread[i], NULL) == 0);
        if (claims[i].accepted) ++winners;
    }
    size_t remaining;
    assert(winners == 4 && stock_remaining(&s, &remaining) == 0 && remaining == 1);
    assert(pthread_barrier_destroy(&gate) == 0);
    assert(stock_destroy(&s) == 0);
    return 0;
}
