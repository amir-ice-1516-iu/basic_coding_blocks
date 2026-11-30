#ifndef CB_RECENT_EVENTS_H
#define CB_RECENT_EVENTS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t *ids;
    size_t capacity;
    size_t count;
} cb_recent_events;

enum cb_event_result { CB_EVENT_NEW, CB_EVENT_REPEAT, CB_EVENT_INVALID };

/* Caller owns and keeps storage alive. Use one context or external locking. */
bool cb_recent_init(cb_recent_events *recent, uint32_t *storage, size_t capacity);

/* Retain ID and refresh its recency. Zero is a valid ID. */
enum cb_event_result cb_recent_observe(cb_recent_events *recent, uint32_t id);

#endif
