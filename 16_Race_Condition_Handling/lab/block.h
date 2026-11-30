#ifndef EB_STOCK_H
#define EB_STOCK_H
#include <pthread.h>
#include <stdbool.h>
#include <stddef.h>

struct stock { pthread_mutex_t lock; size_t free_units; };

/* Share one initialized instance by pointer; never copy a live mutex. */
int stock_init(struct stock *s, size_t free_units);
int stock_destroy(struct stock *s);
/* Return a POSIX-style error, or 0 with accepted=false if insufficient. */
int stock_take(struct stock *s, size_t units, bool *accepted);
int stock_remaining(struct stock *s, size_t *out_units);

#endif
