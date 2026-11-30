#ifndef BCB_EVENT_STORE_H
#define BCB_EVENT_STORE_H
#include <sqlite3.h>
#include <stddef.h>

enum store_result { STORE_INSERTED, STORE_ALREADY_PRESENT, STORE_CONFLICT };

/* Run schema creation at startup, not as a replacement for migrations. */
int store_init(sqlite3 *db);

/* Caller owns a write transaction (BEGIN IMMEDIATE is recommended).
   Supplies an ID of 1-128 bytes, no embedded NUL, and a blob of at most
   4096 bytes. Returns SQLITE_OK and sets result (including on conflict);
   otherwise returns a SQLite status and leaves result unchanged. */
int store_put(sqlite3 *db, const char *id, size_t id_len, const void *data,
              size_t data_len, enum store_result *result);

#endif
