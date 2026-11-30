#define _GNU_SOURCE
#include "file_replace.h"
#include "io_deadline.h"
#include "serial_port.h"
#include <assert.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static void io(void)
{
    int fds[2];
    char data[4] = {0};
    assert(pipe2(fds, O_NONBLOCK | O_CLOEXEC) == 0);
    assert(write(fds[1], "a", 1) == 1);
    struct eb_io_result r = eb_read_exact(fds[0], data, 3, 25);
    assert(r.status == EB_IO_TIMEOUT && r.transferred == 1 && data[0] == 'a');
    /* Buffered bytes survive hangup and are returned before EOF. */
    assert(write(fds[1], "bc", 2) == 2 && close(fds[1]) == 0);
    r = eb_read_exact(fds[0], data, 3, 500);
    assert(r.status == EB_IO_EOF && r.transferred == 2 && memcmp(data, "bc", 2) == 0);
    assert(close(fds[0]) == 0);

    assert(socketpair(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK, 0, fds) == 0);
    assert(write(fds[1], "a", 1) == 1);
    pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
        const struct timespec wait = {.tv_nsec = 20000000L};
        (void)nanosleep(&wait, NULL);
        _exit(write(fds[1], "bc", 2) == 2 ? 0 : 1);
    }
    r = eb_read_exact(fds[0], data, 3, 1000);
    assert(r.status == EB_IO_OK && r.transferred == 3 && memcmp(data, "abc", 3) == 0);
    int status;
    assert(waitpid(child, &status, 0) == child && WIFEXITED(status) && WEXITSTATUS(status) == 0);
    assert(close(fds[0]) == 0 && close(fds[1]) == 0);

    assert(pipe(fds) == 0);
    r = eb_read_exact(fds[0], data, 3, 25);
    assert(r.status == EB_IO_ERROR && r.error == EINVAL && r.transferred == 0);
    assert(eb_read_exact(fds[0], NULL, 0, 25).status == EB_IO_OK);
    assert(close(fds[0]) == 0 && close(fds[1]) == 0);
    assert(eb_read_exact(fds[0], data, 3, 25).error == EBADF);
}

static void serial(void)
{
    int controller = posix_openpt(O_RDWR | O_NOCTTY);
    assert(controller >= 0 && grantpt(controller) == 0 && unlockpt(controller) == 0);
    const char *path = ptsname(controller);
    assert(path != NULL);
    int tty = eb_serial_open(path, B115200);
    assert(tty >= 0);
    struct termios t;
    assert(tcgetattr(tty, &t) == 0);
    assert(cfgetispeed(&t) == B115200 && cfgetospeed(&t) == B115200);
    assert((t.c_cflag & CSIZE) == CS8 && (t.c_lflag & ICANON) == 0);
    assert((fcntl(tty, F_GETFL) & O_NONBLOCK) != 0);
    assert((fcntl(tty, F_GETFD) & FD_CLOEXEC) != 0);
    assert(write(controller, "X\r", 2) == 2);
    char bytes[2];
    assert(eb_read_exact(tty, bytes, sizeof(bytes), 500).status == EB_IO_OK);
    assert(memcmp(bytes, "X\r", sizeof(bytes)) == 0);
    assert(close(tty) == 0 && close(controller) == 0);
    assert(eb_serial_open("/dev/null", B115200) == -1 && errno == ENOTTY);
}

static void files(void)
{
    char dir[] = "/tmp/eb-file-test-XXXXXX";
    assert(mkdtemp(dir) != NULL);
    char path[128];
    assert(snprintf(path, sizeof(path), "%s/state", dir) > 0);
    assert(eb_file_replace(path, "old", 3).status == EB_REPLACE_OK);
    int before = open(path, O_RDONLY);
    assert(before >= 0);
    assert(eb_file_replace(path, "next", 4).status == EB_REPLACE_OK);
    char data[5] = {0};
    assert(read(before, data, 4) == 3 && memcmp(data, "old", 3) == 0);
    assert(close(before) == 0);
    int after = open(path, O_RDONLY);
    assert(after >= 0 && read(after, data, 4) == 4 && memcmp(data, "next", 4) == 0);
    struct stat attributes;
    assert(fstat(after, &attributes) == 0 && (attributes.st_mode & 0077) == 0);
    assert(close(after) == 0);
    assert(eb_file_replace(path, NULL, 1).error == EINVAL);
    char nested[128];
    assert(snprintf(nested, sizeof(nested), "%s/no-replace", dir) > 0);
    assert(mkdir(nested, 0700) == 0);
    struct eb_replace_result failure = eb_file_replace(nested, "no", 2);
    assert(failure.status == EB_REPLACE_FAILED && failure.error != 0);
    assert(rmdir(nested) == 0);
    DIR *directory = opendir(dir);
    assert(directory != NULL);
    struct dirent *item;
    while ((item = readdir(directory)) != NULL)
        assert(strcmp(item->d_name, ".") == 0 || strcmp(item->d_name, "..") == 0 ||
               strcmp(item->d_name, "state") == 0);
    assert(closedir(directory) == 0);
    assert(unlink(path) == 0 && rmdir(dir) == 0);
}

int main(void)
{
    io();
    serial();
    files();
    puts("linux tests passed");
    return 0;
}
