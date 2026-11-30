/* Own a child's lifecycle: nonblocking status, then terminate and reap it. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

static pid_t wait_child(pid_t child, int *status, int flags)
{
    pid_t rc;
    do { rc = waitpid(child, status, flags); } while (rc < 0 && errno == EINTR);
    return rc;
}
int main(void)
{
    pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
        for (;;) (void)pause();
    }
    int status;
    assert(wait_child(child, &status, WNOHANG) == 0);
    /* In a supervisor, display status above and apply this only at a deadline.
     * SIGKILL makes the lab deterministic; allow SIGTERM grace in production. */
    assert(kill(child, SIGKILL) == 0);
    assert(wait_child(child, &status, 0) == child);
    assert(WIFSIGNALED(status) && WTERMSIG(status) == SIGKILL);
    puts("owned child terminated and reaped");
}
