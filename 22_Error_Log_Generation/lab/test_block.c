#include "block.h"
#include <assert.h>
#include <errno.h>
#include <string.h>

int main(void)
{
    FILE *file = tmpfile();
    assert(file != NULL);
    assert(log_write(file, LOG_SAMPLE_TIMEOUT, "meter_sim", 2, 1767225600) == 0);
    assert(log_write(file, LOG_SAMPLE_OK, "foo\tbar", 1, 0) == EINVAL);
    assert(log_write(file, LOG_SAMPLE_OK, "foo\nbar", 1, 0) == EINVAL);
    assert(log_write(file, (enum log_event)-1, "foo", 1, 0) == EINVAL);
    assert(log_write(file, LOG_SAMPLE_FAILED, "foo", 1001, 0) == EINVAL);
    assert(log_write(file, LOG_SAMPLE_FAILED, "too_long_xxxxxxxxxxxxxxxxxxxxxxxx", 1, 0) == EINVAL);
    assert(log_write(file, LOG_SAMPLE_FAILED, "foo", 0, 0) == EINVAL);
    assert(log_write(file, LOG_SAMPLE_FAILED, "foo", 1000, 0) == 0);
    rewind(file);
    char line[96];
    assert(fgets(line, sizeof line, file) != NULL);
    assert(strcmp(line, "2026-01-01T00:00:00Z\tWARN\tsample_timeout\tmeter_sim\t2\n") == 0);
    assert(fgets(line, sizeof line, file) != NULL);
    assert(strcmp(line, "1970-01-01T00:00:00Z\tERROR\tsample_failed\tfoo\t1000\n") == 0);
    assert(fgetc(file) == EOF && !ferror(file));
    assert(fclose(file) == 0);
    return 0;
}
