#ifndef LAB_SIM800_H
#define LAB_SIM800_H
#include <stddef.h>
#include <stdint.h>
enum at_command { AT_PROBE, AT_QUERY_PACKET_ATTACH };
enum at_result { AT_WAIT, AT_OK, AT_ERROR, AT_TIMEOUT, AT_PROTOCOL };
enum at_attach { AT_ATTACH_UNKNOWN, AT_DETACHED, AT_ATTACHED };
struct at_txn {
    char line[48];
    size_t used;
    uint32_t started, budget;
    enum at_command command;
    enum at_result result;
    enum at_attach attachment;
};
const char *at_command_text(enum at_command command);
/* Caller owns one pending transaction. Start timestamps are from a monotonic
 * wrapping millisecond clock. Poll more frequently than a complete wrap. */
int at_start(struct at_txn *t, enum at_command command, uint32_t now, uint32_t budget);
enum at_result at_poll(struct at_txn *t, uint32_t now);
/* Consume up to n bytes, stopping at completion. Process remainder separately.
 * Only t != NULL is supported; data must be non-NULL when n > 0. */
size_t at_feed(struct at_txn *t, const char *data, size_t n, uint32_t now);
/* Educational MQTT 3.1.1 QoS0 header/frame encoder, 127-byte remaining length
 * cap. The topic is a single-level ASCII name. Buffers must not overlap.
 * Returns frame size or 0 on error (output unchanged). No network I/O. */
size_t mqtt_preview(uint8_t *out, size_t capacity, const char *topic, size_t topic_n,
                    const uint8_t *payload, size_t payload_n);
#endif
