/* Render a capped hexadecimal prefix of synthetic bytes. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { HEX_LIMIT = 8, HEX_OUTPUT = HEX_LIMIT * 2 + 1 };
static size_t hex_prefix(const uint8_t *bytes, size_t len, char out[HEX_OUTPUT])
{
    static const char alphabet[] = "0123456789abcdef";
    const size_t take = len < HEX_LIMIT ? len : HEX_LIMIT;
    for (size_t i = 0; i < take; ++i) {
        out[2*i] = alphabet[bytes[i] >> 4];
        out[2*i + 1] = alphabet[bytes[i] & 0xfu];
    }
    out[2*take] = '\0';
    return take;
}

int main(void)
{
    char text[HEX_OUTPUT];
    const uint8_t bytes[] = {0x0a, 0x20, 0xff, 0, 1, 2, 3, 4, 5};
    if (hex_prefix(NULL, 0, text) != 0 || text[0] != '\0') return 1;
    if (hex_prefix(bytes, sizeof(bytes), text) != HEX_LIMIT ||
        strcmp(text, "0a20ff0001020304") != 0) return 1;
    printf("fixture prefix: %s (one byte omitted)\n", text);
    return 0;
}
