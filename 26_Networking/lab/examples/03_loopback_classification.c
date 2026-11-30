#include <arpa/inet.h>
#include <stdio.h>

static int is_loopback(const char *text)
{
    struct in_addr ipv4;
    struct in6_addr ipv6;
    if (inet_pton(AF_INET, text, &ipv4) == 1) {
        return (ntohl(ipv4.s_addr) >> 24) == 127u;
    }
    if (inet_pton(AF_INET6, text, &ipv6) == 1) {
        return IN6_IS_ADDR_LOOPBACK(&ipv6);
    }
    return 0;
}

int main(void)
{
    if (!is_loopback("127.9.8.7") || !is_loopback("::1") ||
        is_loopback("192.0.2.2") || is_loopback("127.example")) {
        return 1;
    }
    puts("Literal IPv4 and IPv6 loopback addresses recognized.");
    return 0;
}
