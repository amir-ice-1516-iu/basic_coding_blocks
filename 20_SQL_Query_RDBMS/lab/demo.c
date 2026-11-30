#include "block.h"
#include <stdio.h>

int main(void)
{
    sqlite3 *db = NULL;
    enum store_result first, second;
    const int opened = sqlite3_open(":memory:", &db);
    const int valid = opened == SQLITE_OK && store_init(db) == SQLITE_OK &&
        sqlite3_exec(db, "BEGIN IMMEDIATE", NULL, NULL, NULL) == SQLITE_OK &&
        store_put(db, "evt-7", 5, "abc", 3, &first) == SQLITE_OK &&
        store_put(db, "evt-7", 5, "abc", 3, &second) == SQLITE_OK &&
        sqlite3_exec(db, "COMMIT", NULL, NULL, NULL) == SQLITE_OK;
    if (valid)
        printf("first insert: %s; retry: %s\n",
               first == STORE_INSERTED ? "inserted" : "unexpected",
               second == STORE_ALREADY_PRESENT ? "already present" : "unexpected");
    else
        fputs("database demonstration failed\n", stderr);
    sqlite3_close(db);
    return !valid;
}
