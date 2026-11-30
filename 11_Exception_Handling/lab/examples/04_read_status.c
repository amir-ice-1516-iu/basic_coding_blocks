/* Distinguish a short record, clean EOF, and stream error. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

enum record_status { RECORD_OK, RECORD_EOF, RECORD_SHORT, RECORD_IO, RECORD_ARGUMENT };

static enum record_status read_record(FILE *file, uint8_t out[3])
{
    if (!file || !out) return RECORD_ARGUMENT;
    uint8_t staging[3];
    const size_t n = fread(staging, 1, sizeof(staging), file);
    if (ferror(file)) return RECORD_IO;
    if (n == sizeof(staging)) {
        memcpy(out, staging, n);
        return RECORD_OK;
    }
    return n == 0 && feof(file) ? RECORD_EOF : RECORD_SHORT;
}

int main(void)
{
    FILE *stream = tmpfile();
    if (!stream) return 1;
    const uint8_t bytes[] = {0x10, 0x20, 0x30, 0x40};
    uint8_t output[] = {0, 0, 0};
    int ok = fwrite(bytes, 1, sizeof(bytes), stream) == sizeof(bytes)
             && fseek(stream, 0, SEEK_SET) == 0
             && read_record(stream, output) == RECORD_OK
             && memcmp(output, bytes, sizeof(output)) == 0
             && read_record(stream, output) == RECORD_SHORT
             && memcmp(output, bytes, sizeof(output)) == 0
             && read_record(stream, output) == RECORD_EOF;
    if (fclose(stream) != 0 || !ok) return 1;
    puts("one valid record, one rejected short record, then clean EOF");
    return 0;
}
