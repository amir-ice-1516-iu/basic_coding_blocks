#include "block.h"
#include <assert.h>
#include <errno.h>
#include <signal.h>
#include <string.h>

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "signal") == 0) {
        (void)signal(SIGTERM, SIG_DFL);
        (void)raise(SIGTERM);
        return 99;
    }
    if (argc == 2 && strcmp(argv[1], "value with spaces") == 0) return 23;
    struct process_result result = {PROCESS_EXITED, 9};
    char value[] = "value with spaces", signaled[] = "signal";
    char *args[] = {argv[0], value, NULL};
    assert(process_run(NULL, args, &result) == EINVAL && result.code == 9);
    assert(process_run("", args, &result) == EINVAL);
    assert(process_run("./this-file-does-not-exist-test-block", args, &result) == ENOENT);
    assert(result.state == PROCESS_EXITED && result.code == 9);
    assert(process_run(argv[0], args, &result) == 0);
    assert(result.state == PROCESS_EXITED && result.code == 23);
    args[1] = signaled;
    assert(process_run(argv[0], args, &result) == 0);
    assert(result.state == PROCESS_SIGNALED && result.code == SIGTERM);
    return 0;
}
