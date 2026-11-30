#include "block.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    sqlite3 *db = NULL;
    sqlite3_stmt *page = NULL;
    enum store_result status;
    int error = sqlite3_open(":memory:", &db);
    if (error == SQLITE_OK)
        error = store_init(db);
    if (error == SQLITE_OK)
        error = sqlite3_exec(db, "BEGIN IMMEDIATE", NULL, NULL, NULL);
    if (error == SQLITE_OK)
        error = store_put(db, "e1", 2, "A", 1, &status);
    if (error == SQLITE_OK)
        error = store_put(db, "e2", 2, "B", 1, &status);
    if (error == SQLITE_OK)
        error = sqlite3_exec(db, "COMMIT", NULL, NULL, NULL);
    if (error == SQLITE_OK)
        error = sqlite3_prepare_v2(db, "SELECT event_id FROM events WHERE event_id>?1 "
                                       "ORDER BY event_id LIMIT ?2", -1, &page, NULL);
    if (error == SQLITE_OK)
        error = sqlite3_bind_text(page, 1, "e1", -1, SQLITE_STATIC);
    if (error == SQLITE_OK)
        error = sqlite3_bind_int(page, 2, 20);
    if (error == SQLITE_OK) {
        error = sqlite3_step(page);
        if (error == SQLITE_ROW) {
            const unsigned char *id = sqlite3_column_text(page, 0);
            if (id != NULL && strcmp((const char *)id, "e2") == 0) {
                printf("page after e1: %s\n", id);
                error = sqlite3_step(page) == SQLITE_DONE ? SQLITE_OK : SQLITE_ERROR;
            }
        }
    }
    sqlite3_finalize(page);
    sqlite3_close(db);
    return error != SQLITE_OK;
}
