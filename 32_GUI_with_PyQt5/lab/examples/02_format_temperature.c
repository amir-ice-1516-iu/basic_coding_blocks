/* Copy display text into caller storage; retain native integer for sorting. */
#include "block.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
static int format_temperature(char *out, size_t cap, int32_t value)
{
    if (!cap) { return 0; }
    if (telemetry_status_at(&value, 1, 0) < 0) { out[0] = '\0'; return 0; }
    const int32_t magnitude = value < 0 ? -value : value; /* validated above */
    const int n = snprintf(out, cap, "%s%" PRId32 ".%03" PRId32 " C",
                           value < 0 ? "-" : "", magnitude / 1000, magnitude % 1000);
    if (n < 0 || (size_t)n >= cap) { out[0] = '\0'; return 0; }
    return 1;
}
int main(void)
{
    char text[32];
    assert(format_temperature(text, sizeof text, -125));
    assert(strcmp(text, "-0.125 C") == 0);
    puts(text);
    assert(!format_temperature(text, 4, 1000) && !*text);
    return 0;
}
