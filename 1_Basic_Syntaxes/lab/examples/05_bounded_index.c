#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define LEN(a) (sizeof(a) / sizeof((a)[0]))

static bool lookup_channel(const uint16_t *values, size_t count, size_t index,
                           uint16_t *out)
{
    if (!values || !out || index >= count) return false;
    *out = values[index];
    return true;
}

int main(void)
{
    const uint16_t adc[] = {90, 230, 400};
    uint16_t value = 7;
    if (lookup_channel(adc, LEN(adc), LEN(adc), &value) || value != 7 ||
        !lookup_channel(adc, LEN(adc), 2, &value) || value != 400 ||
        lookup_channel(adc, LEN(adc), SIZE_MAX, &value)) return 1;
    puts("index validation: last channel readable, one-past-end refused");
    return 0;
}
