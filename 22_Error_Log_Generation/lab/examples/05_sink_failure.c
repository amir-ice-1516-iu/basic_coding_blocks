#include "block.h"
#include <errno.h>

/* On Linux, /dev/full models a sink that rejects every write. */
int main(void)
{
    FILE *sink = fopen("/dev/full", "wb");
    if (sink == NULL)
        return 1;
    const int configured = setvbuf(sink, NULL, _IONBF, 0);
    const int result = configured == 0
        ? log_write(sink, LOG_SAMPLE_FAILED, "meter_sim", 1, 1767225600) : 0;
    fclose(sink);
    if (result != EIO)
        return 1;
    puts("log failure detected; fallback must not recursively use this sink");
    return 0;
}
