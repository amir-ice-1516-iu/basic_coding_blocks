/* Give protocol sizes a checked compile-time contract. */
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

enum { HEADER_BYTES = 2, BODY_BYTES = 8, FRAME_BYTES = HEADER_BYTES + BODY_BYTES };
_Static_assert(CHAR_BIT == 8, "wire protocol requires octets");
_Static_assert(FRAME_BYTES <= UINT8_MAX, "length field cannot represent frame");
_Static_assert(HEADER_BYTES == 2, "serializer offsets depend on header size");

static void init_frame(uint8_t frame[static FRAME_BYTES], uint8_t version)
{
    for (size_t i = 0; i < FRAME_BYTES; ++i) frame[i] = 0;
    frame[0] = version;
    frame[1] = FRAME_BYTES;
}

int main(void)
{
    uint8_t frame[FRAME_BYTES];
    init_frame(frame, 1);
    if (frame[0] != 1 || frame[1] != FRAME_BYTES || frame[FRAME_BYTES-1] != 0)
        return 1;
    puts("the compiler checks wire assumptions; serialization writes explicit fields");
    return 0;
}
