#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

typedef ssize_t (*sink_write)(void *, const unsigned char *, size_t);

/* Only for blocking sinks. Propagate EAGAIN to an outer poll/deadline loop. */
static int write_all(sink_write sink, void *state, const unsigned char *input,
                     size_t length)
{
    while (length != 0) {
        /* Don’t pass a count near POSIX SSIZE_MAX to a device. */
        const size_t request = length < 4096 ? length : 4096;
        ssize_t n = sink(state, input, request);
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) return -1;
        if (n == 0 || (size_t)n > request) { errno = EIO; return -1; }
        input += n;
        length -= (size_t)n;
    }
    return 0;
}

struct fake_sink { bool first; size_t size; unsigned char bytes[8]; };

static ssize_t fake_write(void *state, const unsigned char *data, size_t n)
{
    struct fake_sink *sink = state;
    if (sink->first) { sink->first = false; errno = EINTR; return -1; }
    if (n && sink->size > 2) return 0;
    size_t take = n > 2 ? 2 : n;
    memcpy(sink->bytes + sink->size, data, take);
    sink->size += take;
    return (ssize_t)take;
}

int main(void)
{
    struct fake_sink fake = {.first = true};
    const unsigned char input[] = "ping";
    if (write_all(fake_write, &fake, input, 4) != 0 ||
        fake.size != 4 || memcmp(fake.bytes, input, 4) != 0 ||
        write_all(fake_write, &fake, input, 1) == 0 || errno != EIO) return 1;
    puts("write all: retries EINTR, completes short writes, rejects zero progress");
    return 0;
}
