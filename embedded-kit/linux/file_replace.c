#define _GNU_SOURCE
#include "file_replace.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int sync_retry(int fd)
{
    int rc;
    do { rc = fsync(fd); } while (rc < 0 && errno == EINTR);
    return rc;
}

struct eb_replace_result eb_file_replace(const char *path, const void *data,
                                         size_t length)
{
    if (path == NULL || *path == '\0' || (data == NULL && length != 0))
        return (struct eb_replace_result){EB_REPLACE_FAILED, EINVAL};
    const char *slash = strrchr(path, '/');
    const char *name = slash ? slash + 1 : path;
    if (!*name || strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
        return (struct eb_replace_result){EB_REPLACE_FAILED, EINVAL};
    size_t prefix = slash ? (size_t)(slash - path) : 0;
    const char tail[] = "/.eb-replace-XXXXXX";
    if (prefix > SIZE_MAX - sizeof(tail) - 2)
        return (struct eb_replace_result){EB_REPLACE_FAILED, ENAMETOOLONG};
    char *tmp = malloc(prefix + sizeof(tail) + 2);
    if (tmp == NULL) return (struct eb_replace_result){EB_REPLACE_FAILED, ENOMEM};
    if (prefix != 0) { memcpy(tmp, path, prefix); tmp[prefix] = '\0'; }
    else strcpy(tmp, slash ? "/" : ".");
    const size_t end = strlen(tmp);
    int parent = open(tmp, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (parent < 0) {
        int e = errno; free(tmp);
        return (struct eb_replace_result){EB_REPLACE_FAILED, e};
    }
    memcpy(tmp + end, tail, sizeof(tail));
    int fd = mkostemp(tmp, O_CLOEXEC);
    if (fd < 0) {
        int e = errno; (void)close(parent); free(tmp);
        return (struct eb_replace_result){EB_REPLACE_FAILED, e};
    }
    const unsigned char *p = data;
    size_t remaining = length;
    int error = 0;
    while (remaining != 0) {
        size_t request = remaining > (size_t)SSIZE_MAX ? (size_t)SSIZE_MAX : remaining;
        ssize_t n = write(fd, p, request);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) { error = n == 0 ? EIO : errno; break; }
        p += (size_t)n;
        remaining -= (size_t)n;
    }
    if (error == 0 && sync_retry(fd) < 0) error = errno;
    if (close(fd) < 0 && error == 0) error = errno;
    if (error == 0 && rename(tmp, path) < 0) error = errno;
    enum eb_replace_status status = EB_REPLACE_OK;
    if (error != 0) {
        status = EB_REPLACE_FAILED;
        (void)unlink(tmp);
    } else if (sync_retry(parent) < 0) {
        status = EB_REPLACE_SYNC_UNCERTAIN;
        error = errno;
    }
    (void)close(parent);
    free(tmp);
    return (struct eb_replace_result){status, error};
}
