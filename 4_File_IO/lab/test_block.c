#define _POSIX_C_SOURCE 200809L
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "block.h"

int main(void)
{
    char folder[] = "/tmp/cb-snapshot-test-XXXXXX";
    assert(mkdtemp(folder));
    char path[sizeof(folder) + 16], special[sizeof(folder) + 16];
    assert(snprintf(path, sizeof(path), "%s/checkpoint", folder) > 0);
    assert(snprintf(special, sizeof(special), "%s/special", folder) > 0);
    char buffer[8] = {0};
    size_t size = 99;

    assert(cb_snapshot_read(path, buffer, sizeof(buffer), &size) < 0 && errno == ENOENT);
    assert(size == 99);
    assert(cb_snapshot_write(path, "old", 3) == 0);
    assert(cb_snapshot_write(path, "new!", 4) == 0);
    assert(cb_snapshot_read(path, buffer, 4, &size) == 0);
    assert(size == 4 && memcmp(buffer, "new!", 4) == 0);
    assert(cb_snapshot_read(path, buffer, 3, &size) < 0 && errno == EFBIG && size == 4);

    assert(mkfifo(special, 0600) == 0);
    assert(cb_snapshot_read(special, buffer, 8, &size) < 0 && errno == EINVAL);
    assert(unlink(special) == 0);
    assert(mkdir(special, 0700) == 0);
    assert(cb_snapshot_write(special, "no", 2) < 0);
    assert(rmdir(special) == 0);
    assert(cb_snapshot_write(path, NULL, 0) == 0);
    assert(cb_snapshot_read(path, NULL, 0, &size) == 0 && size == 0);

    DIR *dir = opendir(folder);
    assert(dir);
    for (struct dirent *entry; (entry = readdir(dir));)
        assert(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0 ||
               strcmp(entry->d_name, "checkpoint") == 0);
    assert(closedir(dir) == 0);
    assert(unlink(path) == 0 && rmdir(folder) == 0);
    puts("snapshot read/write contracts passed");
    return 0;
}
