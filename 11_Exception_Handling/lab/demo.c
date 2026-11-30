#include "block.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t settings;
    enum cb_setting_status status = cb_parse_period("1000", 4, &settings);
    if (status != CB_SETTING_OK) return 1;
    printf("Accepted: %" PRIu32 " ms\n", settings);
    status = cb_parse_period("60001", 5, &settings);
    printf("Rejected: %s; current=%" PRIu32 " ms\n", cb_setting_message(status), settings);
    return status == CB_SETTING_RANGE ? 0 : 1;
}
