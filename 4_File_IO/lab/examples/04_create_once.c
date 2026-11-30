#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

static int create_private(const char *path)
{
    return open(path, O_WRONLY | O_CLOEXEC | O_CREAT | O_EXCL, S_IRUSR | S_IWUSR);
}

int main(void)
{
    char dir[] = "/tmp/cb-create-demo-XXXXXX";
    if (!mkdtemp(dir)) return 1;
    char path[sizeof(dir) + 8];
    (void)snprintf(path, sizeof(path), "%s/job", dir);
    int fd = create_private(path);
    struct stat metadata;
    if (fd < 0 || fstat(fd, &metadata) != 0 || (metadata.st_mode & 077) != 0 ||
        write(fd, "x", 1) != 1 || close(fd) != 0) return 1;
    if (create_private(path) >= 0 || errno != EEXIST ||
        stat(path, &metadata) != 0 || metadata.st_size != 1 ||
        unlink(path) != 0 || rmdir(dir) != 0) return 1;
    puts("exclusive creation: never truncates an existing file");
    return 0;
}
