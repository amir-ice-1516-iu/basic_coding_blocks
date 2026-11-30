#include "block.h"
#include <stdio.h>

/* A savepoint can discard an optional batch without rolling back earlier work. */
int main(void)
{
    sqlite3 *db = NULL;
    sqlite3_stmt *query = NULL;
    int rc = sqlite3_open(":memory:", &db);
    if (rc == SQLITE_OK)
        rc = sqlite3_exec(db,
            "CREATE TABLE items(name TEXT); BEGIN IMMEDIATE;"
            "INSERT INTO items VALUES('keep'); SAVEPOINT optional;"
            "INSERT INTO items VALUES('discard'); ROLLBACK TO optional;"
            "RELEASE optional; COMMIT;", NULL, NULL, NULL);
    if (rc == SQLITE_OK)
        rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM items", -1, &query, NULL);
    int count = -1;
    if (rc == SQLITE_OK && sqlite3_step(query) == SQLITE_ROW)
        count = sqlite3_column_int(query, 0);
    sqlite3_finalize(query);
    sqlite3_close(db);
    printf("rows after savepoint rollback: %d\n", count);
    return count != 1;
}
