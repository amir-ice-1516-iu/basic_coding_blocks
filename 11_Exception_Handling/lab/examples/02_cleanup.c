/* One cleanup path preserves the first meaningful error. */
#include <stdio.h>

enum outcome { OK, OPEN_FAILED, WRITE_FAILED, CLOSE_FAILED };

static enum outcome write_example(int inject_failure, unsigned *releases)
{
    enum outcome outcome = OK;
    FILE *stream = tmpfile(); /* Private temporary host fixture. */
    if (!stream) return OPEN_FAILED;
    if (inject_failure || fputs("sample\n", stream) == EOF) {
        outcome = WRITE_FAILED;
        goto cleanup;
    }
cleanup:
    if (fclose(stream) == EOF && outcome == OK) outcome = CLOSE_FAILED;
    ++*releases;
    return outcome;
}

int main(void)
{
    unsigned releases = 0;
    if (write_example(0, &releases) != OK || releases != 1 ||
        write_example(1, &releases) != WRITE_FAILED || releases != 2) return 1;
    puts("one cleanup path closes the resource on success or injected failure");
    return 0;
}
