#include "block.h"
#include <stdio.h>
#include <string.h>
int main(void)
{
    struct at_txn t;
    if (!at_start(&t, AT_QUERY_PACKET_ATTACH, 100U, 50U)) { return 1; }
    const char *cmd = at_command_text(AT_QUERY_PACKET_ATTACH);
    printf("TX %.*s (offline)\n", (int)(strlen(cmd) - 1U), cmd);
    const char a[] = "\r\nRING\r\n+CG";
    const char b[] = "ATT: 1\r\nOK\r\n";
    (void)at_feed(&t, a, sizeof a - 1U, 101);
    (void)at_feed(&t, b, sizeof b - 1U, 102);
    if (t.result != AT_OK || t.attachment != AT_ATTACHED) { return 1; }
    puts("GPRS attach reported; no verified IP or broker connection");
    uint8_t packet[32];
    const size_t count = mqtt_preview(packet, sizeof packet, "temp", 4, (const uint8_t *)"24", 2);
    if (!count) { return 1; }
    printf("MQTT preview, not sent:");
    for (size_t i = 0; i < count; ++i) { printf(" %02x", (unsigned)packet[i]); }
    puts("");
    return 0;
}
