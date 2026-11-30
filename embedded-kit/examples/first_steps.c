#include "byte_ring.h"
#include "tick_debounce.h"
#include "wire_bytes.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint8_t storage[4], frame[4], value;
    eb_byte_ring ring;
    if (!eb_ring_init(&ring, storage, sizeof(storage))) return 1;
    if (!eb_ring_push(&ring, 'A') || !eb_ring_pop(&ring, &value)) return 1;
    printf("First out: %c\n", (int)value);

    eb_debounce button = eb_debounce_init(false, 0, 20);
    (void)eb_debounce_update(&button, true, 10);
    if (eb_debounce_update(&button, true, 30))
        puts("Button stable after 20 ticks");

    if (!eb_write_le32(frame, sizeof(frame), UINT32_C(1000))) return 1;
    printf("Frame CRC: %04" PRIX16 "\n",
           eb_crc16_ccitt_false(frame, sizeof(frame)));
    return 0;
}
