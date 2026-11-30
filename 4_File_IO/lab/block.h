#ifndef CB_SNAPSHOT_IO_H
#define CB_SNAPSHOT_IO_H

#include <stddef.h>

#define CB_SNAPSHOT_MAX_BYTES ((size_t)1048576)

/* Local, trusted paths only. On failure errno is set; partially read bytes
 * may have changed the caller's buffer but out_size is untouched. */
int cb_snapshot_read(const char *path, void *buffer, size_t capacity, size_t *out_size);

/* Stage, file-sync, and atomically replace. Does not sync the directory.
 * Subject to local filesystem rename semantics. One writer per pathname. */
int cb_snapshot_write(const char *path, const void *buffer, size_t length);

#endif
