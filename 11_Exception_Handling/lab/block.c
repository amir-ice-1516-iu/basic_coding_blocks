#include "block.h"

#define PERIOD_MIN UINT32_C(50)
#define PERIOD_MAX UINT32_C(60000)

enum cb_setting_status cb_parse_period(const char *bytes, size_t len, uint32_t *out)
{
    if (!bytes || !out) return CB_SETTING_ARGUMENT;
    if (len == 0 || len > 5) return CB_SETTING_FORMAT;
    for (size_t i = 0; i < len; ++i) {
        unsigned char c = (unsigned char)bytes[i];
        if (c < 0x30u || c > 0x39u) return CB_SETTING_FORMAT;
    }
    uint32_t value = 0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t digit = (uint32_t)(unsigned char)bytes[i] - UINT32_C(0x30);
        if (value > (PERIOD_MAX - digit) / UINT32_C(10)) return CB_SETTING_RANGE;
        value = value * UINT32_C(10) + digit;
    }
    if (value < PERIOD_MIN) return CB_SETTING_RANGE;
    *out = value;
    return CB_SETTING_OK;
}

const char *cb_setting_message(enum cb_setting_status status)
{
    switch (status) {
    case CB_SETTING_OK: return "ok";
    case CB_SETTING_ARGUMENT: return "invalid caller argument";
    case CB_SETTING_FORMAT: return "expected one to five ASCII decimal digits";
    case CB_SETTING_RANGE: return "period must be 50..60000 ms";
    default: return "unknown setting error";
    }
}
