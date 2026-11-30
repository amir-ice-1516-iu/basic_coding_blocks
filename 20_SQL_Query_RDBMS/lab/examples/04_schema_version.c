#include "block.h"
#include <stdio.h>

static int version(sqlite3 *db, int *out)
{
    sqlite3_stmt *statement = NULL;
    int rc = sqlite3_prepare_v2(db, "PRAGMA user_version", -1, &statement, NULL);
    if (rc == SQLITE_OK) {
        rc = sqlite3_step(statement);
        if (rc == SQLITE_ROW) {
            *out = sqlite3_column_int(statement, 0);
            rc = SQLITE_OK;
        }
    }
    int finished = sqlite3_finalize(statement);
    return rc == SQLITE_OK ? finished : rc;
}

int main(void)
{
    sqlite3 *db = NULL;
    int current = -1;
    int rc = sqlite3_open(":memory:", &db);
    if (rc == SQLITE_OK)
        rc = version(db, &current);
    if (rc == SQLITE_OK && current == 0)
        rc = sqlite3_exec(db, "BEGIN IMMEDIATE; CREATE TABLE settings(key TEXT PRIMARY KEY);"
                             "PRAGMA user_version=1; COMMIT;", NULL, NULL, NULL);
    if (rc == SQLITE_OK)
        rc = version(db, &current);
    sqlite3_close(db);
    printf("schema version: %d\n", current);
    return rc != SQLITE_OK || current != 1;
}
