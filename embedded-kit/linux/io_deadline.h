#ifndef EB_IO_DEADLINE_H
#define EB_IO_DEADLINE_H
#include <stddef.h>
#include <stdint.h>

enum eb_io_status { EB_IO_OK, EB_IO_TIMEOUT, EB_IO_EOF, EB_IO_ERROR };
struct eb_io_result {
    enum eb_io_status status;
    size_t transferred;
    int error; /* errno value on EB_IO_ERROR; zero otherwise */
};

/* Read from an exclusively owned O_NONBLOCK byte stream (pipe, connected
 * stream socket, or compatible tty). timeout_ms is one total budget and must
 * be positive. Partial bytes are retained; the caller chooses recovery.
 * Not for regular files, datagrams, or Linux ttys where a zero read is normal.
 * Do not change descriptor flags or close the descriptor concurrently. */
struct eb_io_result eb_read_exact(int fd, void *buffer, size_t length,
                                  uint32_t timeout_ms);
#endif
