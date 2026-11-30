/* Anonymous pipe transfers bytes from one child; parent closes its write end. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int ends[2];
    assert(pipe(ends) == 0);
    pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
        (void)close(ends[0]);
        static const char result[] = "ok";
        ssize_t n;
        do { n = write(ends[1], result, 2); } while (n < 0 && errno == EINTR);
        (void)close(ends[1]);
        _exit(n == 2 ? 0 : 1);
    }
    assert(close(ends[1]) == 0);
    char result[2];
    size_t offset = 0;
    while (offset < sizeof result) {
        ssize_t n = read(ends[0], result + offset, sizeof result - offset);
        if (n < 0 && errno == EINTR) continue;
        assert(n > 0);
        offset += (size_t)n;
    }
    assert(close(ends[0]) == 0);
    int status;
    pid_t reaped;
    do { reaped = waitpid(child, &status, 0); } while (reaped < 0 && errno == EINTR);
    assert(reaped == child && WIFEXITED(status) && WEXITSTATUS(status) == 0);
    assert(memcmp(result, "ok", sizeof result) == 0);
    puts("pipe transferred ok before reap");
}
