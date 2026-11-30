#include "byte_ring.h"
#include "tick_debounce.h"
#include "wire_bytes.h"
#include <assert.h>
#include <stdio.h>

static void rings(void)
{
    uint8_t storage[4], value = 99;
    eb_byte_ring r;
    assert(!eb_ring_init(&r, storage, 0));
    assert(!eb_ring_push(&r, 1));
    assert(eb_ring_init(&r, storage, sizeof(storage)));
    assert(!eb_ring_pop(&r, &value) && value == 99);
    for (uint8_t i = 1; i <= 4; ++i) assert(eb_ring_push(&r, i));
    assert(!eb_ring_push(&r, 9));
    assert(eb_ring_pop(&r, &value) && value == 1);
    assert(eb_ring_push(&r, 5));
    for (uint8_t i = 2; i <= 5; ++i) {
        assert(eb_ring_pop(&r, &value) && value == i);
    }
    assert(!eb_ring_pop(&r, &value));
    assert(eb_ring_init(&r, storage, 1));
    assert(eb_ring_push(&r, 7) && !eb_ring_push(&r, 8));
    assert(eb_ring_pop(&r, &value) && value == 7);
}

static void ticks_and_switches(void)
{
    assert(!eb_tick_elapsed(1, UINT32_MAX - 1, 4));
    assert(eb_tick_elapsed(2, UINT32_MAX - 1, 4));
    eb_debounce d = eb_debounce_init(false, UINT32_MAX - 8, 4);
    assert(!eb_debounce_update(&d, true, UINT32_MAX - 5));
    assert(!eb_debounce_update(&d, false, UINT32_MAX - 3));
    assert(!eb_debounce_update(&d, true, UINT32_MAX - 1));
    assert(!eb_debounce_update(&d, true, 1));
    assert(eb_debounce_update(&d, true, 2) && d.stable);
    assert(!eb_debounce_update(&d, true, 7));
    assert(!eb_debounce_update(&d, false, 9));
    assert(eb_debounce_update(&d, false, 13) && !d.stable);
    d = eb_debounce_init(false, 0, 0);
    assert(eb_debounce_update(&d, true, 0));
}

static void wire(void)
{
    uint8_t bytes[5] = {0};
    uint32_t value = 7;
    assert(!eb_read_le32(bytes, 3, &value) && value == 7);
    assert(!eb_write_le32(bytes, 3, UINT32_C(0xffffffff)) && bytes[0] == 0);
    assert(eb_write_le32(bytes + 1, 4, UINT32_C(0xfe8c1234)));
    assert(bytes[1] == 0x34 && bytes[4] == 0xfe);
    assert(eb_read_le32(bytes + 1, 4, &value) && value == UINT32_C(0xfe8c1234));
    assert(eb_crc16_ccitt_false((const uint8_t *)"123456789", 9) == 0x29b1);
    assert(eb_crc16_ccitt_false(NULL, 0) == 0xffff);
}

int main(void)
{
    rings();
    ticks_and_switches();
    wire();
    puts("firmware tests passed");
    return 0;
}
