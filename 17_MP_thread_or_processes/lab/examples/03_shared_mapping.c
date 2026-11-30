/* Linux: MAP_SHARED transfers a small fixed result without marshaling. */
#define _DEFAULT_SOURCE
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int *result = mmap(NULL, sizeof *result, PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    assert(result != MAP_FAILED);
    *result = 0;
    pid_t child = fork();
    assert(child >= 0);
    if (child == 0) {
        *result = 21;
        _exit(0);
    }
    int status;
    pid_t reaped;
    do { reaped = waitpid(child, &status, 0); } while (reaped < 0 && errno == EINTR);
    assert(reaped == child && WIFEXITED(status) && WEXITSTATUS(status) == 0);
    /* Single writer; parent inspects only after child exit. Concurrent access
     * would require process-shared synchronization. */
    assert(*result == 21);
    printf("shared mapping result=%d\n", *result);
    assert(munmap(result, sizeof *result) == 0);
}
