#include "block.h"
#include <string.h>
const char *at_command_text(enum at_command command)
{
    switch (command) {
    case AT_PROBE: return "AT\r";
    case AT_QUERY_PACKET_ATTACH: return "AT+CGATT?\r";
    default: return NULL;
    }
}
int at_start(struct at_txn *t, enum at_command command, uint32_t now, uint32_t budget)
{
    if (!t || !at_command_text(command) || !budget || budget > UINT32_MAX / 2U) { return 0; }
    *t = (struct at_txn){.started = now, .budget = budget, .command = command,
                        .result = AT_WAIT, .attachment = AT_ATTACH_UNKNOWN};
    return 1;
}
enum at_result at_poll(struct at_txn *t, uint32_t now)
{
    if (t->result == AT_WAIT && (uint32_t)(now - t->started) >= t->budget) {
        t->result = AT_TIMEOUT;
    }
    return t->result;
}
static void finish_line(struct at_txn *t)
{
    t->line[t->used] = '\0';
    if (strcmp(t->line, "OK") == 0) {
        t->result = (t->command == AT_QUERY_PACKET_ATTACH && t->attachment == AT_ATTACH_UNKNOWN)
                    ? AT_PROTOCOL : AT_OK;
    } else if (strcmp(t->line, "ERROR") == 0 || strncmp(t->line, "+CME ERROR:", 11) == 0
               || strncmp(t->line, "+CMS ERROR:", 11) == 0) {
        t->result = AT_ERROR;
    } else if (t->command == AT_QUERY_PACKET_ATTACH && strncmp(t->line, "+CGATT:", 7) == 0) {
        enum at_attach a = AT_ATTACH_UNKNOWN;
        if (strcmp(t->line, "+CGATT: 1") == 0) { a = AT_ATTACHED; }
        if (strcmp(t->line, "+CGATT: 0") == 0) { a = AT_DETACHED; }
        if (a == AT_ATTACH_UNKNOWN || t->attachment != AT_ATTACH_UNKNOWN) {
            t->result = AT_PROTOCOL;
        } else {
            t->attachment = a;
        }
    }
    t->used = 0;
}
size_t at_feed(struct at_txn *t, const char *data, size_t n, uint32_t now)
{
    if (at_poll(t, now) != AT_WAIT || (!data && n)) { return 0; }
    size_t i = 0;
    for (; i < n && t->result == AT_WAIT; ++i) {
        const unsigned char c = (unsigned char)data[i];
        if (c == '\n') {
            if (t->used && t->line[t->used - 1U] == '\r') { --t->used; finish_line(t); }
            else { t->result = AT_PROTOCOL; }
        } else if ((t->used && t->line[t->used - 1U] == '\r') ||
                   (c != '\r' && (c < 32U || c > 126U)) || t->used == sizeof t->line - 1U) {
            t->result = AT_PROTOCOL;
        } else {
            t->line[t->used++] = (char)c;
        }
    }
    return i;
}
size_t mqtt_preview(uint8_t *out, size_t capacity, const char *topic, size_t topic_n,
                    const uint8_t *payload, size_t payload_n)
{
    if (!out || !topic || !topic_n || topic_n > 125U ||
        (!payload && payload_n) || payload_n > 125U - topic_n) { return 0; }
    const size_t remaining = 2U + topic_n + payload_n;
    if (capacity < 2U + remaining) { return 0; }
    for (size_t i = 0; i < topic_n; ++i) {
        const char c = topic[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '-' || c == '_')) { return 0; }
    }
    out[0] = 0x30; /* PUBLISH, QoS 0, no DUP/RETAIN */
    out[1] = (uint8_t)remaining;
    out[2] = 0; /* two-byte big-endian topic length */
    out[3] = (uint8_t)topic_n;
    memcpy(out + 4U, topic, topic_n);
    if (payload_n) { memcpy(out + 4U + topic_n, payload, payload_n); }
    return 2U + remaining;
}
