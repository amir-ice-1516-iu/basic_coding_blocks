#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int append_record(int fd, const char *record, size_t n)
{
    if (!record || n == 0 || n > 128 || record[n - 1] != '\n' ||
        memchr(record, '\n', n - 1) != NULL) { errno = EINVAL; return -1; }
    ssize_t written;
    do { written = write(fd, record, n); } while (written < 0 && errno == EINTR);
    /* Short write may have left a partial tail; do not claim success. */
    if (written >= 0 && (size_t)written != n) { errno = EIO; return -1; }
    return written < 0 ? -1 : 0;
}

int main(void)
{
    FILE *log = tmpfile();
    if (!log) return 1;
    int fd = fileno(log);
    if (fcntl(fd, F_SETFL, O_APPEND) < 0 ||
        append_record(fd, "evt=1\n", 6) != 0 || lseek(fd, 0, SEEK_SET) < 0 ||
        append_record(fd, "evt=2\n", 6) != 0 ||
        append_record(fd, "bad", 3) == 0 || lseek(fd, 0, SEEK_SET) < 0) return 1;
    char got[12];
    if (read(fd, got, sizeof(got)) != (ssize_t)sizeof(got) ||
        memcmp(got, "evt=1\nevt=2\n", sizeof(got)) != 0 || fclose(log) != 0)
        return 1;
    puts("record append: whole bounded lines, fail on malformed records");
    return 0;
}
