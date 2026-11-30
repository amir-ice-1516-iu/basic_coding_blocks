#include <stdio.h>
#include <string.h>

/* Text only. On insufficient capacity we do not alter the output. */
static int label(const char *device, int is_alarm, char *out, size_t size)
{
    const char *state = is_alarm ? "ALARM" : "NORMAL";
    size_t a = strlen(device), b = strlen(state);
    if (size < b + 3u || a > size - b - 3u) {
        return 0;
    }
    memcpy(out, device, a);
    memcpy(out + a, ": ", 2);
    memcpy(out + a + 2u, state, b + 1u);
    return 1;
}

int main(void)
{
    char out[32];
    if (label("rack A", 1, out, 6) || !label("rack A", 1, out, sizeof out) ||
        strcmp(out, "rack A: ALARM") != 0) {
        return 1;
    }
    puts(out);
    return 0;
}
