/* Apply one explicit lock order to requests in either transfer direction. */
#include <assert.h>
#include <stdbool.h>
#include <pthread.h>
#include <stdio.h>

struct balances { pthread_mutex_t a_lock, b_lock; unsigned a, b; };
bool move_one(struct balances *s, bool a_to_b)
{
    assert(pthread_mutex_lock(&s->a_lock) == 0);
    assert(pthread_mutex_lock(&s->b_lock) == 0);
    unsigned *src = a_to_b ? &s->a : &s->b;
    unsigned *dst = a_to_b ? &s->b : &s->a;
    /* Constant initialized total in this example guarantees no overflow. */
    bool ok = *src != 0U;
    if (ok) { --*src; ++*dst; }
    assert(pthread_mutex_unlock(&s->b_lock) == 0);
    assert(pthread_mutex_unlock(&s->a_lock) == 0);
    return ok;
}
static void *forward(void *context) { assert(move_one(context, true)); return NULL; }
static void *back(void *context) { assert(move_one(context, false)); return NULL; }
int main(void)
{
    struct balances state = {PTHREAD_MUTEX_INITIALIZER, PTHREAD_MUTEX_INITIALIZER, 2, 2};
    pthread_t first, second;
    assert(pthread_create(&first, NULL, forward, &state) == 0);
    assert(pthread_create(&second, NULL, back, &state) == 0);
    assert(pthread_join(first, NULL) == 0 && pthread_join(second, NULL) == 0);
    assert(state.a == 2U && state.b == 2U);
    assert(pthread_mutex_destroy(&state.a_lock) == 0 && pthread_mutex_destroy(&state.b_lock) == 0);
    puts("both directions acquire A then B; total preserved");
}
