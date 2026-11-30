#include "../block.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int send_all(int fd, const unsigned char *buf, size_t size)
{
    while (size != 0u) {
        ssize_t n = write(fd, buf, size);
        if (n < 0 && errno == EINTR) {
            continue;
        }
        if (n <= 0) {
            return 0;
        }
        buf += (size_t)n;
        size -= (size_t)n;
    }
    return 1;
}

static int count_ok(void *context, const unsigned char *payload, size_t n)
{
    size_t *calls = context;
    if (n != 2u || memcmp("ok", payload, n) != 0) {
        return 1;
    }
    ++*calls;
    return 0;
}

int main(void)
{
    int sockets[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, sockets) != 0) {
        return 1;
    }
    const unsigned char frame[] = {0, 0, 0, 2, 'o', 'k'};
    unsigned char storage[4], input[2];
    frame_decoder d;
    size_t calls = 0;
    int ok = send_all(sockets[0], frame, sizeof frame) &&
             shutdown(sockets[0], SHUT_WR) == 0 &&
             frame_init(&d, storage, sizeof storage);
    while (ok) {
        ssize_t n = read(sockets[1], input, sizeof input);
        if (n == 0) {
            ok = frame_finish(&d);
            break;
        }
        if (n < 0 && errno == EINTR) {
            continue;
        }
        ok = n > 0 && frame_feed(&d, input, (size_t)n, count_ok, &calls);
    }
    close(sockets[0]);
    close(sockets[1]);
    if (!ok || calls != 1u) {
        return 1;
    }
    puts("One complete frame delivered over an in-process Unix socket pair.");
    return 0;
}
