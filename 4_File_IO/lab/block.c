#define _GNU_SOURCE
#include "block.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int fail(int error)
{
    errno = error;
    return -1;
}

static ssize_t read_retry(int fd, void *buffer, size_t length)
{
    ssize_t count;
    do { count = read(fd, buffer, length); } while (count < 0 && errno == EINTR);
    return count;
}

int cb_snapshot_read(const char *path, void *buffer, size_t capacity, size_t *out_size)
{
    if (!path || !out_size || (capacity && !buffer) || capacity > CB_SNAPSHOT_MAX_BYTES)
        return fail(EINVAL);
    const int fd = open(path, O_RDONLY | O_CLOEXEC | O_NONBLOCK | O_NOFOLLOW);
    if (fd < 0) return -1;

    struct stat st;
    int error = 0;
    size_t size = 0;
    if (fstat(fd, &st) < 0) error = errno;
    else if (!S_ISREG(st.st_mode)) error = EINVAL;
    while (!error && size < capacity) {
        ssize_t n = read_retry(fd, (unsigned char *)buffer + size, capacity - size);
        if (n < 0) error = errno;
        else if (n == 0) break;
        else size += (size_t)n;
    }
    if (!error && size == capacity) {
        unsigned char extra;
        ssize_t n = read_retry(fd, &extra, 1);
        if (n < 0) error = errno;
        else if (n > 0) error = EFBIG;
    }
    if (close(fd) < 0 && !error) error = errno;
    if (error) return fail(error);
    *out_size = size;
    return 0;
}

int cb_snapshot_write(const char *path, const void *buffer, size_t length)
{
    if (!path || !*path || (length && !buffer) || length > CB_SNAPSHOT_MAX_BYTES)
        return fail(EINVAL);

    const char suffix[] = ".tmp.XXXXXX";
    /* App-owned destinations use reasonably sized paths. Keep heap bounded. */
    const size_t path_size = strnlen(path, 4096);
    if (path_size == 4096 || path[path_size - 1] == '/') return fail(EINVAL);
    char *temporary = malloc(path_size + sizeof(suffix));
    if (!temporary) return fail(ENOMEM);
    memcpy(temporary, path, path_size);
    memcpy(temporary + path_size, suffix, sizeof(suffix));

    int fd = mkostemp(temporary, O_CLOEXEC);
    if (fd < 0) {
        int error = errno;
        free(temporary);
        return fail(error);
    }

    int error = 0;
    size_t sent = 0;
    while (!error && sent < length) {
        ssize_t n = write(fd, (const unsigned char *)buffer + sent, length - sent);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) error = n == 0 ? EIO : errno;
        else sent += (size_t)n;
    }
    if (!error) {
        int status;
        do { status = fsync(fd); } while (status < 0 && errno == EINTR);
        if (status < 0) error = errno;
    }
    if (close(fd) < 0 && !error) error = errno;
    if (!error && rename(temporary, path) < 0) error = errno;
    if (error) (void)unlink(temporary);
    free(temporary);
    return error ? fail(error) : 0;
}
