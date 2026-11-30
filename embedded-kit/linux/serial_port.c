#define _DEFAULT_SOURCE
#include "serial_port.h"
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <unistd.h>

int eb_serial_open(const char *path, speed_t speed)
{
    if (path == NULL || speed == B0) { errno = EINVAL; return -1; }
    int fd = open(path, O_RDWR | O_NOCTTY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) return -1;
    struct termios t;
    if (tcgetattr(fd, &t) == 0) {
        cfmakeraw(&t);
        t.c_cflag &= (tcflag_t)~(PARENB | CSTOPB | CSIZE | CRTSCTS);
        t.c_cflag |= CS8 | CLOCAL | CREAD;
        t.c_iflag &= (tcflag_t)~(IXON | IXOFF | IXANY);
        t.c_cc[VMIN] = 1;
        t.c_cc[VTIME] = 0;
        if (cfsetispeed(&t, speed) == 0 && cfsetospeed(&t, speed) == 0 &&
            tcsetattr(fd, TCSANOW, &t) == 0) return fd;
    }
    int error = errno;
    (void)close(fd);
    errno = error;
    return -1;
}
