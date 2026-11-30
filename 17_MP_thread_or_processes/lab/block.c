#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <errno.h>
#include <spawn.h>
#include <stddef.h>
#include <sys/wait.h>

extern char **environ;

int process_run(const char *path, char *const argv[], struct process_result *out)
{
    if (path == NULL || *path == '\0' || argv == NULL || argv[0] == NULL ||
        out == NULL) return EINVAL;
    pid_t child;
    int rc = posix_spawn(&child, path, NULL, NULL, argv, environ);
    if (rc != 0) return rc;

    for (;;) {
        int status;
        pid_t waited = waitpid(child, &status, 0);
        if (waited == -1 && errno == EINTR) continue;
        if (waited == -1) return errno;
        if (WIFEXITED(status)) {
            *out = (struct process_result){PROCESS_EXITED, WEXITSTATUS(status)};
            return 0;
        }
        if (WIFSIGNALED(status)) {
            *out = (struct process_result){PROCESS_SIGNALED, WTERMSIG(status)};
            return 0;
        }
    }
}
