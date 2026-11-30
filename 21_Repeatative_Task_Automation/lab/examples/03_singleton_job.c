#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    char path[] = "/tmp/bcb-lock-demo-XXXXXX";
    int fd = mkstemp(path);
    if (fd < 0)
        return 1;
    struct flock lock = {.l_type = F_WRLCK, .l_whence = SEEK_SET, .l_start = 0, .l_len = 0};
    if (fcntl(fd, F_SETLK, &lock) != 0) {
        close(fd);
        unlink(path);
        return 1;
    }
    pid_t peer = fork();
    if (peer == 0) {
        int rc = fcntl(fd, F_SETLK, &lock);
        _exit(rc == -1 && (errno == EACCES || errno == EAGAIN) ? 0 : 1);
    }
    int status = 0;
    pid_t waited = -1;
    if (peer > 0)
        do {
            waited = waitpid(peer, &status, 0);
        } while (waited < 0 && errno == EINTR);
    const int success = waited == peer && peer > 0 && WIFEXITED(status) && WEXITSTATUS(status) == 0;
    const int closed = close(fd);
    const int removed = unlink(path);
    puts(success ? "overlapping job skipped" : "singleton test failed");
    return !success || closed != 0 || removed != 0;
}
