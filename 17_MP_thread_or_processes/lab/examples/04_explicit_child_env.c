/* Spawn a trusted helper with an explicit, minimal environment. */
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <errno.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "child") == 0) {
        const char *mode = getenv("LAB_MODE");
        return mode && strcmp(mode, "local") == 0 && !getenv("LAB_DO_NOT_PASS") ? 0 : 1;
    }
    assert(setenv("LAB_DO_NOT_PASS", "example-only", 1) == 0);
    char command[] = "child";
    char setting[] = "LAB_MODE=local";
    char *args[] = {argv[0], command, NULL};
    char *environment[] = {setting, NULL};
    pid_t child;
    assert(posix_spawn(&child, argv[0], NULL, NULL, args, environment) == 0);
    int status;
    pid_t reaped;
    do { reaped = waitpid(child, &status, 0); } while (reaped < 0 && errno == EINTR);
    assert(reaped == child && WIFEXITED(status) && WEXITSTATUS(status) == 0);
    puts("helper gets the explicit setting, not the parent's extra variable");
}
