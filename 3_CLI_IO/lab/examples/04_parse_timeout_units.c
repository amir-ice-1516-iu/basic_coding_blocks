#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static bool timeout_ms(const char *s, uint32_t *out)
{
    uint32_t count = 0;
    const char *p = s;
    for (; *p >= '0' && *p <= '9'; ++p) {
        uint32_t digit = (uint32_t)(*p - '0');
        if (count > (UINT32_MAX - digit) / UINT32_C(10)) return false;
        count = count * UINT32_C(10) + digit;
    }
    if (p == s) return false;
    uint32_t units = strcmp(p, "ms") == 0 ? 1u : strcmp(p, "s") == 0 ? 1000u : 0u;
    if (!units || count == 0 || count > UINT32_MAX / units) return false;
    *out = count * units;
    return true;
}

int main(void)
{
    uint32_t timeout = 0;
    if (!timeout_ms("3s", &timeout) || timeout != 3000 ||
        !timeout_ms("125ms", &timeout) || timeout != 125 ||
        timeout_ms("3", &timeout) || timeout_ms("4294968s", &timeout) ||
        timeout_ms("0s", &timeout) || timeout_ms("-1ms", &timeout) ||
        timeout != 125) return 1;
    puts("timeout units: converts ms/s, rejects missing units and overflow");
    return 0;
}
