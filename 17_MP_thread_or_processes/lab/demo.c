#include "block.h"
#include <pthread.h>
#include <stdio.h>
#include <string.h>

static void *compute(void *context)
{
    *(int *)context = 1 + 4 + 9;
    return NULL;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--child") == 0) return 3;
    int thread_value = 0;
    pthread_t thread;
    if (pthread_create(&thread, NULL, compute, &thread_value) != 0) return 1;
    if (pthread_join(thread, NULL) != 0) return 1;
    char option[] = "--child";
    char *child_args[] = {argv[0], option, NULL};
    struct process_result result;
    if (process_run(argv[0], child_args, &result) != 0 ||
        result.state != PROCESS_EXITED) return 1;
    printf("thread result=%d, child exit=%d\n", thread_value, result.code);
    return thread_value == 14 && result.code == 3 ? 0 : 1;
}
