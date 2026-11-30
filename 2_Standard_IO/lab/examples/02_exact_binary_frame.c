#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Return a distinct result for clean EOF, partial frames, and I/O errors. */
enum frame_result { FRAME_OK, FRAME_DONE, FRAME_SHORT, FRAME_IO };

static enum frame_result read_u16le(FILE *input, uint16_t *out)
{
    unsigned char bytes[2];
    const size_t n = fread(bytes, 1, sizeof(bytes), input);
    if (ferror(input)) return FRAME_IO;
    if (n == 0) return FRAME_DONE;
    if (n != sizeof(bytes)) return FRAME_SHORT;
    *out = (uint16_t)((uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8));
    return FRAME_OK;
}

int main(void)
{
    FILE *input = tmpfile();
    if (!input) return 1;
    const unsigned char data[] = {0x34, 0x12, 0x99};
    uint16_t value = 0;
    const bool pass = fwrite(data, 1, sizeof(data), input) == sizeof(data) &&
        fseek(input, 0, SEEK_SET) == 0 &&
        read_u16le(input, &value) == FRAME_OK && value == 0x1234 &&
        read_u16le(input, &value) == FRAME_SHORT && value == 0x1234 &&
        read_u16le(input, &value) == FRAME_DONE;
    if (fclose(input) != 0 || !pass) return 1;
    puts("binary read: one complete frame, one short frame, then EOF");
    return 0;
}
