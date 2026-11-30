#define _POSIX_C_SOURCE 200809L
#include "block.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* Single-process demo. A service must coordinate reopen with its rotator. */
int main(void)
{
    char dir[] = "/tmp/bcb-log-demo-XXXXXX";
    if (mkdtemp(dir) == NULL)
        return 1;
    char active[128], previous[128];
    snprintf(active, sizeof active, "%s/current.tsv", dir);
    snprintf(previous, sizeof previous, "%s/previous.tsv", dir);
    int ok = 0;
    FILE *fp = fopen(active, "wb");
    if (fp != NULL) {
        const int wrote = log_write(fp, LOG_SAMPLE_OK, "meter_sim", 1, 1767225600);
        const int closed = fclose(fp);
        ok = wrote == 0 && closed == 0 && rename(active, previous) == 0;
    }
    if (ok) {
        fp = fopen(active, "wb");
        ok = fp != NULL;
        if (ok) {
            const int wrote = log_write(fp, LOG_SAMPLE_TIMEOUT, "meter_sim", 1, 1767225601);
            const int closed = fclose(fp);
            ok = wrote == 0 && closed == 0;
        }
    }
    if (ok)
        puts("archived a closed log and wrote the next event to a new file");
    unlink(active);
    unlink(previous);
    return rmdir(dir) != 0 || !ok;
}
