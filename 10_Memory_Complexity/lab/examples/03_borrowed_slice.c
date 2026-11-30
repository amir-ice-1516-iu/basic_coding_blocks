/* Inspect a length-prefixed payload without copying it. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

struct slice { const uint8_t *data; size_t len; };
static bool inspect_frame(const uint8_t *input, size_t bytes, struct slice *payload)
{
    if (!input || bytes == 0 || !payload || (size_t)input[0] != bytes - 1)
        return false;
    *payload = (struct slice){input + 1, bytes - 1};
    return true;
}

int main(void)
{
    const uint8_t frame[] = {3, 0xaa, 0xbb, 0xcc}, empty[] = {0};
    struct slice view;
    if (!inspect_frame(frame, sizeof(frame), &view) || view.len != 3 ||
        view.data != &frame[1] || inspect_frame(frame, 3, &view) || view.len != 3 ||
        !inspect_frame(empty, sizeof(empty), &view) || view.len != 0)
        return 1;
    puts("payload borrows the original buffer; no allocation and no byte copy");
    return 0;
}
