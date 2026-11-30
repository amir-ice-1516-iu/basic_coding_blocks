/* MQTT payload is binary: an embedded zero must survive length framing. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    uint8_t frame[16];
    const uint8_t payload[] = {0, 255, 4};
    const uint8_t expected[] = {0x30, 6, 0, 1, 'x', 0, 255, 4};
    const size_t n = mqtt_preview(frame, sizeof frame, "x", 1, payload, sizeof payload);
    assert(n == sizeof expected && memcmp(frame, expected, sizeof expected) == 0);
    printf("Encoded %zu bytes offline, including binary payload\n", n);
    return 0;
}
