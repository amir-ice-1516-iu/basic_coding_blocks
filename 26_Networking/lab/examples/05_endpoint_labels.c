#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>

static int endpoint_label(const char *host, unsigned int port, char *out, size_t cap)
{
    unsigned char ip[16];
    const char *format;
    if (port == 0u || port > 65535u) {
        return 0;
    }
    if (inet_pton(AF_INET, host, ip) == 1) {
        format = "%s:%u";
    } else if (inet_pton(AF_INET6, host, ip) == 1) {
        format = "[%s]:%u";
    } else {
        return 0;
    }
    int result = snprintf(out, cap, format, host, port);
    return result >= 0 && (size_t)result < cap;
}

int main(void)
{
    char label[64];
    if (!endpoint_label("2001:db8::1", 8443, label, sizeof label) ||
        strcmp(label, "[2001:db8::1]:8443") != 0 ||
        endpoint_label("192.0.2.1", 80, label, 2) ||
        endpoint_label("192.0.2.1", 65536, label, sizeof label) ||
        !endpoint_label("192.0.2.1", 80, label, sizeof label)) {
        return 1;
    }
    puts(label);
    return 0;
}
