#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    char path[] = "event-store-test-XXXXXX";
    const int fd = mkstemp(path);
    assert(fd >= 0 && close(fd) == 0);
    sqlite3 *db = NULL;
    assert(sqlite3_open(path, &db) == SQLITE_OK);
    assert(store_init(db) == SQLITE_OK);
    enum store_result status = STORE_CONFLICT;
    assert(store_put(db, "ok", 2, "A", 1, &status) == SQLITE_MISUSE);
    assert(status == STORE_CONFLICT);
    assert(sqlite3_exec(db, "BEGIN IMMEDIATE", NULL, NULL, NULL) == SQLITE_OK);
    const char key[] = "a'\"?--";
    const char payload[] = {'a','\0','c'};
    assert(store_put(db, key, strlen(key), payload, sizeof payload, &status) == SQLITE_OK);
    assert(status == STORE_INSERTED);
    assert(store_put(db, "empty", 5, NULL, 0, &status) == SQLITE_OK);
    assert(status == STORE_INSERTED);
    assert(sqlite3_exec(db, "COMMIT", NULL, NULL, NULL) == SQLITE_OK);
    assert(sqlite3_close(db) == SQLITE_OK);

    assert(sqlite3_open(path, &db) == SQLITE_OK);
    assert(sqlite3_exec(db, "BEGIN IMMEDIATE", NULL, NULL, NULL) == SQLITE_OK);
    assert(store_put(db, key, strlen(key), payload, sizeof payload, &status) == SQLITE_OK);
    assert(status == STORE_ALREADY_PRESENT);
    assert(store_put(db, "empty", 5, NULL, 0, &status) == SQLITE_OK);
    assert(status == STORE_ALREADY_PRESENT);
    assert(store_put(db, "new", 3, "D", 1, &status) == SQLITE_OK);
    assert(status == STORE_INSERTED);
    assert(store_put(db, key, strlen(key), "changed", 7, &status) == SQLITE_OK);
    assert(status == STORE_CONFLICT);
    assert(sqlite3_exec(db, "ROLLBACK", NULL, NULL, NULL) == SQLITE_OK);
    assert(sqlite3_exec(db, "BEGIN IMMEDIATE", NULL, NULL, NULL) == SQLITE_OK);
    assert(store_put(db, "new", 3, "D", 1, &status) == SQLITE_OK);
    assert(status == STORE_INSERTED);
    assert(store_put(db, "a\0b", 3, "D", 1, &status) == SQLITE_MISUSE);
    assert(sqlite3_exec(db, "ROLLBACK", NULL, NULL, NULL) == SQLITE_OK);
    assert(sqlite3_close(db) == SQLITE_OK);
    assert(unlink(path) == 0);
    return 0;
}
