#ifndef CB_SETTINGS_H
#define CB_SETTINGS_H
#include <stddef.h>
#include <stdint.h>

enum cb_setting_status { CB_SETTING_OK, CB_SETTING_ARGUMENT, CB_SETTING_FORMAT,
                         CB_SETTING_RANGE };

/* Parse a complete ASCII decimal unsigned period 50..60000. Caller supplies
 * readable bytes, not necessarily NUL-terminated. Failure leaves *out alone. */
enum cb_setting_status cb_parse_period(const char *bytes, size_t len, uint32_t *out);
const char *cb_setting_message(enum cb_setting_status status);
#endif
