/* Keep terminal status distinct from whether the packet service is attached. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int attach_ready(const char *reply)
{
    struct at_txn t;
    if (!at_start(&t, AT_QUERY_PACKET_ATTACH, 10, 40)) { return 0; }
    (void)at_feed(&t, reply, strlen(reply), 11);
    return t.result == AT_OK && t.attachment == AT_ATTACHED;
}
int main(void)
{
    assert(!attach_ready("+CGATT: 0\r\nOK\r\n"));
    assert(!attach_ready("+CGATT: 1\r\nERROR\r\n"));
    assert(!attach_ready("OK\r\n"));
    assert(attach_ready("+CGATT: 1\r\nOK\r\n"));
    puts("Packet service may proceed to IP setup, not yet MQTT");
    return 0;
}
