#define _POSIX_C_SOURCE 200809L
#include "block.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Return 1 on change, 0 when equal, -1 on unexpected storage errors. */
static int save_small_if_changed(const char *path, const char *value, size_t len)
{
    char previous[32];
    size_t n = 0;
    if (len > sizeof(previous)) { errno = EINVAL; return -1; }
    if (cb_snapshot_read(path, previous, sizeof(previous), &n) == 0) {
        if (n == len && memcmp(previous, value, n) == 0) return 0;
    } else if (errno != ENOENT && errno != EFBIG) return -1;
    return cb_snapshot_write(path, value, len) == 0 ? 1 : -1;
}

int main(void)
{
    char dir[] = "/tmp/cb-save-change-XXXXXX";
    if (!mkdtemp(dir)) return 1;
    char path[sizeof(dir) + 8];
    (void)snprintf(path, sizeof(path), "%s/flag", dir);
    if (save_small_if_changed(path, "normal", 6) != 1 ||
        save_small_if_changed(path, "normal", 6) != 0 ||
        save_small_if_changed(path, "alert", 5) != 1 ||
        unlink(path) != 0 || rmdir(dir) != 0) return 1;
    puts("save only changed: create once, skip identical, write change");
    return 0;
}
