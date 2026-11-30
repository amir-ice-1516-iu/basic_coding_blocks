#include <signal.h>
#include <stdio.h>

/* A signal handler only asks for shutdown; the main thread performs cleanup. */
static volatile sig_atomic_t stop;

static void request_stop(int signum)
{
    (void)signum;
    stop = 1;
}

int main(void)
{
    if (signal(SIGTERM, request_stop) == SIG_ERR)
        return 1;
    unsigned completed = 0;
    for (unsigned batch = 0; batch < 4 && !stop; ++batch) {
        printf("completed batch %u\n", ++completed);
        if (batch == 1 && raise(SIGTERM) != 0)
            return 1;
    }
    puts("cleanup in main, not in signal handler");
    return completed != 2 || !stop;
}
