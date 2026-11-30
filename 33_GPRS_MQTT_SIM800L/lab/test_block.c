#include "block.h"
#include <assert.h>
#include <string.h>
static void feed(struct at_txn *t, const char *s, uint32_t now)
{
    (void)at_feed(t, s, strlen(s), now);
}
int main(void)
{
    struct at_txn t;
    assert(!at_start(&t, AT_PROBE, 0, 0));
    assert(at_start(&t, AT_PROBE, UINT32_MAX - 3U, 10));
    feed(&t, "AT\r\nRING\r\nO", UINT32_MAX);
    assert(at_poll(&t, 4) == AT_WAIT);
    assert(at_feed(&t, "K\r\nRING\r\n", 9, 5) == 3);
    assert(at_poll(&t, 9) == AT_OK);
    assert(at_start(&t, AT_PROBE, 0, 1));
    assert(at_feed(&t, "OK\r\n", 4, 1) == 0 && t.result == AT_TIMEOUT);
    assert(at_start(&t, AT_PROBE, 0, 100));
    feed(&t, "+CME ERROR: 3\r\n", 1);
    assert(t.result == AT_ERROR);
    assert(at_start(&t, AT_QUERY_PACKET_ATTACH, 0, 100));
    feed(&t, "OK\r\n", 9);
    assert(t.result == AT_PROTOCOL);
    assert(at_start(&t, AT_QUERY_PACKET_ATTACH, 0, 100));
    feed(&t, "+CGATT: 0\r\nOK\r\n", 9);
    assert(t.result == AT_OK && t.attachment == AT_DETACHED);
    assert(at_start(&t, AT_QUERY_PACKET_ATTACH, 0, 100));
    feed(&t, "+CGATT: 2\r\n", 9);
    assert(t.result == AT_PROTOCOL);
    assert(at_start(&t, AT_PROBE, 0, 100));
    char too_long[100];
    memset(too_long, 'A', sizeof too_long);
    assert(at_feed(&t, too_long, sizeof too_long, 3) < sizeof too_long);
    assert(t.result == AT_PROTOCOL);
    uint8_t packet[128] = {0x5a};
    const uint8_t expected[] = {0x30, 4, 0, 1, 'a', 'x'};
    assert(!mqtt_preview(packet, 4, "a", 1, (const uint8_t *)"x", 1));
    assert(packet[0] == 0x5a);
    assert(!mqtt_preview(packet, sizeof packet, "+", 1, NULL, 0));
    assert(mqtt_preview(packet, sizeof packet, "a", 1, (const uint8_t *)"x", 1) == sizeof expected);
    assert(memcmp(packet, expected, sizeof expected) == 0);
    assert(mqtt_preview(packet, sizeof packet, "a", 1, NULL, 0) == 5);
    return 0;
}
