#include "block.h"
#include <string.h>

int store_init(sqlite3 *db)
{
    if (db == NULL)
        return SQLITE_MISUSE;
    return sqlite3_exec(db,
        "CREATE TABLE IF NOT EXISTS events ("
        "  event_id TEXT PRIMARY KEY NOT NULL,"
        "  payload BLOB NOT NULL CHECK(typeof(payload)='blob')"
        ")", NULL, NULL, NULL);
}

int store_put(sqlite3 *db, const char *id, size_t id_len, const void *data,
              size_t data_len, enum store_result *result)
{
    if (db == NULL || id == NULL || id_len == 0 || id_len > 128 ||
        memchr(id, '\0', id_len) != NULL || data_len > 4096 ||
        (data_len != 0 && data == NULL) || result == NULL ||
        sqlite3_get_autocommit(db))
        return SQLITE_MISUSE;

    sqlite3_stmt *stmt = NULL;
    int rc = sqlite3_prepare_v2(db,
        "INSERT INTO events(event_id,payload) VALUES (?1,?2) "
        "ON CONFLICT(event_id) DO NOTHING", -1, &stmt, NULL);
    if (rc == SQLITE_OK)
        rc = sqlite3_bind_text(stmt, 1, id, (int)id_len, SQLITE_TRANSIENT);
    if (rc == SQLITE_OK) {
        rc = data_len == 0 ? sqlite3_bind_zeroblob(stmt, 2, 0)
                          : sqlite3_bind_blob(stmt, 2, data, (int)data_len, SQLITE_TRANSIENT);
    }
    if (rc == SQLITE_OK)
        rc = sqlite3_step(stmt);
    const int finish_insert = sqlite3_finalize(stmt);
    if (rc != SQLITE_DONE)
        return rc;
    if (finish_insert != SQLITE_OK)
        return finish_insert;
    if (sqlite3_changes(db) == 1) {
        *result = STORE_INSERTED;
        return SQLITE_OK;
    }

    stmt = NULL;
    rc = sqlite3_prepare_v2(db, "SELECT payload FROM events WHERE event_id=?1",
                            -1, &stmt, NULL);
    if (rc == SQLITE_OK)
        rc = sqlite3_bind_text(stmt, 1, id, (int)id_len, SQLITE_TRANSIENT);
    if (rc == SQLITE_OK)
        rc = sqlite3_step(stmt);
    enum store_result local = STORE_CONFLICT;
    if (rc == SQLITE_ROW) {
        const void *existing = sqlite3_column_blob(stmt, 0);
        const int length = sqlite3_column_bytes(stmt, 0);
        if (existing == NULL && sqlite3_errcode(db) == SQLITE_NOMEM) {
            rc = SQLITE_NOMEM;
        } else if ((size_t)length == data_len &&
                   (data_len == 0 || (existing != NULL &&
                    memcmp(existing, data, data_len) == 0))) {
            local = STORE_ALREADY_PRESENT;
        }
    }
    const int finish_select = sqlite3_finalize(stmt);
    if (rc != SQLITE_ROW)
        return rc == SQLITE_DONE ? SQLITE_CORRUPT : rc;
    if (finish_select != SQLITE_OK)
        return finish_select;
    *result = local;
    return SQLITE_OK;
}
