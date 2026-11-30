#define _POSIX_C_SOURCE 200809L
#include "block.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    char folder[] = "/tmp/cb-snapshot-demo-XXXXXX";
    if (!mkdtemp(folder)) {
        perror("mkdtemp");
        return 1;
    }
    char path[sizeof(folder) + 16];
    snprintf(path, sizeof(path), "%s/checkpoint", folder);
    const char sample[] = "sample_id=42";
    char result[32];
    size_t used = 0;
    int status = cb_snapshot_write(path, sample, sizeof(sample) - 1);
    if (status == 0) status = cb_snapshot_read(path, result, sizeof(result), &used);
    if (status == 0) printf("%.*s\n", (int)used, result);
    else perror("checkpoint");
    (void)unlink(path);
    if (rmdir(folder) < 0) {
        perror("rmdir");
        return 1;
    }
    return status == 0 ? 0 : 1;
}
