#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* A short write lock can fail cleanly instead of blocking forever. */
int main(void)
{
    char path[] = "/tmp/bcb-sqlite-demo-XXXXXX";
    const int fd = mkstemp(path);
    if (fd < 0)
        return 1;
    if (close(fd) != 0) {
        unlink(path);
        return 1;
    }
    sqlite3 *owner = NULL, *other = NULL;
    const int setup = sqlite3_open(path, &owner) == SQLITE_OK &&
                      sqlite3_open(path, &other) == SQLITE_OK &&
                      sqlite3_busy_timeout(other, 20) == SQLITE_OK &&
                      sqlite3_exec(owner, "BEGIN IMMEDIATE", NULL, NULL, NULL) == SQLITE_OK;
    const int got_busy = setup &&
        sqlite3_exec(other, "BEGIN IMMEDIATE", NULL, NULL, NULL) == SQLITE_BUSY;
    sqlite3_close(other);
    sqlite3_close(owner);
    const int removed = unlink(path);
    puts(got_busy ? "second writer returned SQLITE_BUSY" : "busy scenario failed");
    return !got_busy || removed != 0;
}
