#ifndef EB_FILE_REPLACE_H
#define EB_FILE_REPLACE_H
#include <stddef.h>

enum eb_replace_status {
    EB_REPLACE_OK, EB_REPLACE_FAILED, EB_REPLACE_SYNC_UNCERTAIN
};
struct eb_replace_result {
    enum eb_replace_status status;
    int error;
};

/* Atomically replace an absolute path or path relative to a stable cwd.
 * Parent path must be trusted and stable, single writer; does not preserve
 * metadata of the old target. Creates a private (0600 or stricter) file.
 * SYNC_UNCERTAIN means rename happened but directory sync failed: the new
 * file may be live now; it is not confirmed durable. Read back before retry.
 * Local filesystems only; real power-loss guarantees depend on hardware. */
struct eb_replace_result eb_file_replace(const char *path, const void *data,
                                         size_t length);
#endif
