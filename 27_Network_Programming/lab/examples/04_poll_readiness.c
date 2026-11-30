#include <errno.h>
#include <poll.h>
#include <stdio.h>
#include <unistd.h>

static int ready_now(struct pollfd *reader)
{
    int n;
    do {
        n = poll(reader, 1, 0); /* A nonblocking readiness probe, not a read. */
    } while (n < 0 && errno == EINTR);
    return n;
}

int main(void)
{
    int fds[2];
    if (pipe(fds) != 0) {
        return 1;
    }
    struct pollfd reader = {.fd = fds[0], .events = POLLIN};
    int ok = ready_now(&reader) == 0 && write(fds[1], "x", 1) == 1 &&
             ready_now(&reader) == 1 && (reader.revents & POLLIN) != 0;
    close(fds[0]);
    close(fds[1]);
    if (ok) {
        puts("Empty pipe was not ready; after a write, POLLIN was set.");
    }
    return !ok;
}
