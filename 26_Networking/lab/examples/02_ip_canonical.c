#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    struct in6_addr address;
    char display[INET6_ADDRSTRLEN];
    if (inet_pton(AF_INET6, "2001:0db8:0:0:0:0:0:1", &address) != 1 ||
        inet_ntop(AF_INET6, &address, display, sizeof display) == NULL ||
        strcmp(display, "2001:db8::1") != 0) {
        return 1;
    }
    puts(display);
    return 0;
}
