#define _POSIX_C_SOURCE 200809L
#include "io_deadline.h"
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <time.h>
#include <unistd.h>

static int monotonic_ns(uint64_t *out)
{
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC, &t) == -1) return -1;
    *out = (uint64_t)t.tv_sec * UINT64_C(1000000000) + (uint64_t)t.tv_nsec;
    return 0;
}

struct eb_io_result eb_read_exact(int fd, void *buffer, size_t length,
                                  uint32_t timeout_ms)
{
    if (fd < 0 || timeout_ms == 0 || (buffer == NULL && length != 0))
        return (struct eb_io_result){EB_IO_ERROR, 0, EINVAL};
    if (length == 0) return (struct eb_io_result){EB_IO_OK, 0, 0};
    uint64_t start;
    if (monotonic_ns(&start) == -1)
        return (struct eb_io_result){EB_IO_ERROR, 0, errno};
    const uint64_t budget = (uint64_t)timeout_ms * UINT64_C(1000000);
    int flags = fcntl(fd, F_GETFL);
    if (flags == -1) return (struct eb_io_result){EB_IO_ERROR, 0, errno};
    if ((flags & O_NONBLOCK) == 0)
        return (struct eb_io_result){EB_IO_ERROR, 0, EINVAL};

    size_t done = 0;
    unsigned char *dst = buffer;
    while (done < length) {
        uint64_t now;
        if (monotonic_ns(&now) == -1)
            return (struct eb_io_result){EB_IO_ERROR, done, errno};
        const uint64_t elapsed = now - start;
        if (elapsed >= budget) return (struct eb_io_result){EB_IO_TIMEOUT, done, 0};
        const uint64_t left = budget - elapsed;
        const uint64_t rounded_ms = (left + UINT64_C(999999)) / UINT64_C(1000000);
        const int wait = rounded_ms > INT_MAX ? INT_MAX : (int)rounded_ms;
        struct pollfd p = {.fd = fd, .events = POLLIN};
        int ready = poll(&p, 1, wait);
        if (ready < 0) {
            if (errno == EINTR) continue;
            return (struct eb_io_result){EB_IO_ERROR, done, errno};
        }
        if (ready == 0) continue;
        if ((p.revents & POLLNVAL) != 0)
            return (struct eb_io_result){EB_IO_ERROR, done, EBADF};
        if (monotonic_ns(&now) == -1)
            return (struct eb_io_result){EB_IO_ERROR, done, errno};
        if (now - start >= budget)
            return (struct eb_io_result){EB_IO_TIMEOUT, done, 0};

        size_t request = length - done;
        if (request > (size_t)SSIZE_MAX) request = (size_t)SSIZE_MAX;
        /* POLLHUP may arrive with unread buffered data: read before EOF. */
        ssize_t n = read(fd, dst + done, request);
        if (n > 0) done += (size_t)n;
        else if (n == 0) return (struct eb_io_result){EB_IO_EOF, done, 0};
        else {
            int error = errno;
            if (error == EINTR) continue;
            if ((error == EAGAIN || error == EWOULDBLOCK) &&
                (p.revents & (POLLERR | POLLHUP)) == 0) continue;
            return (struct eb_io_result){EB_IO_ERROR, done, error};
        }
    }
    return (struct eb_io_result){EB_IO_OK, done, 0};
}
