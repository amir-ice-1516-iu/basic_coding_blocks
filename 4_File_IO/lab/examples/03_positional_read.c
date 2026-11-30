#define _POSIX_C_SOURCE 200809L
#define _FILE_OFFSET_BITS 64
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

/* One byte at a fixed offset; does not affect others using the cursor. */
static int read_at(int fd, int64_t offset, unsigned char *out)
{
    if (offset < 0 || !out) { errno = EINVAL; return -1; }
    unsigned char byte;
    ssize_t n;
    do { n = pread(fd, &byte, 1, (off_t)offset); } while (n < 0 && errno == EINTR);
    if (n == 1) { *out = byte; return 1; }
    return n == 0 ? 0 : -1;
}

int main(void)
{
    FILE *temp = tmpfile();
    if (!temp) return 1;
    int fd = fileno(temp);
    unsigned char byte = 0;
    if (write(fd, "ABC", 3) != 3 || lseek(fd, 1, SEEK_SET) != 1 ||
        read_at(fd, 2, &byte) != 1 || byte != 'C' ||
        lseek(fd, 0, SEEK_CUR) != 1 || read_at(fd, 3, &byte) != 0 ||
        byte != 'C' || read_at(fd, -1, &byte) != -1 || fclose(temp) != 0) return 1;
    puts("pread: fixed offset, cursor unchanged; EOF preserves caller value");
    return 0;
}
