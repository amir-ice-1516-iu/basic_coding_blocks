#include "block.h"
#include <string.h>

static int device_char(unsigned char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') || c == '_' || c == '-';
}

static int decimal(const char *s, size_t n, uint32_t max, uint32_t *out)
{
    uint32_t value = 0;
    if (n == 0 || (n > 1 && *s == '0'))
        return -1;
    for (size_t i = 0; i < n; ++i) {
        const unsigned char c = (unsigned char)s[i];
        if (c < '0' || c > '9')
            return -1;
        const uint32_t digit = (uint32_t)(c - '0');
        if (digit > max || value > (max - digit) / 10u)
            return -1;
        value = value * 10u + digit;
    }
    *out = value;
    return 0;
}

int reading_parse(const char *bytes, size_t len, struct reading *out)
{
    if (bytes == NULL || out == NULL || len < 3 || len > 64 ||
        memcmp(bytes, "v1\t", 3) != 0)
        return -1;
    if (bytes[len - 1] == '\n')
        --len;
    size_t i = 3;
    while (i < len && device_char((unsigned char)bytes[i]))
        ++i;
    const size_t device_len = i - 3;
    if (i == len || bytes[i] != '\t' || device_len == 0 || device_len > 32)
        return -1;
    const size_t seq_start = ++i;
    while (i < len && bytes[i] != '\t')
        ++i;
    struct reading result = {{0}, 0, 0};
    if (i == len || decimal(bytes + seq_start, i - seq_start, UINT32_MAX,
                           &result.sequence) != 0)
        return -1;
    ++i;
    const int negative = i < len && bytes[i] == '-';
    i += (size_t)negative;
    uint32_t magnitude;
    if (decimal(bytes + i, len - i, 1000000u, &magnitude) != 0 ||
        (negative && magnitude == 0))
        return -1;
    result.millivolts = negative ? -(int32_t)magnitude : (int32_t)magnitude;
    memcpy(result.device, bytes + 3, device_len);
    *out = result;
    return 0;
}
