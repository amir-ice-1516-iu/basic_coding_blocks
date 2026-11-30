#include "block.h"
#include <assert.h>
#include <string.h>

int main(void)
{
    uint32_t period = 42;
    const char raw[] = {0x35, 0x30};
    assert(cb_parse_period(raw, sizeof(raw), &period) == CB_SETTING_OK && period == 50);
    assert(cb_parse_period("60000", 5, &period) == CB_SETTING_OK && period == 60000);
    assert(cb_parse_period("60001", 5, &period) == CB_SETTING_RANGE && period == 60000);
    assert(cb_parse_period("49", 2, &period) == CB_SETTING_RANGE && period == 60000);
    assert(cb_parse_period("9999x", 5, &period) == CB_SETTING_FORMAT);
    assert(cb_parse_period("1\0", 2, &period) == CB_SETTING_FORMAT);
    assert(cb_parse_period("-1", 2, &period) == CB_SETTING_FORMAT);
    assert(cb_parse_period("", 0, &period) == CB_SETTING_FORMAT);
    assert(cb_parse_period("111111", 6, &period) == CB_SETTING_FORMAT);
    assert(cb_parse_period(NULL, 0, &period) == CB_SETTING_ARGUMENT);
    assert(cb_parse_period("123", 3, NULL) == CB_SETTING_ARGUMENT);
    assert(strcmp(cb_setting_message((enum cb_setting_status)99), "unknown setting error") == 0);
    return 0;
}
