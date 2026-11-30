#include "block.h"
#include <stdio.h>

int main(void)
{
    const char *cidrs[] = {"0.0.0.0/0", "192.0.2.0/24", "192.0.2.64/26", "2001:db8::/32"};
    const char *labels[] = {"default", "lab", "meter subnet", "IPv6 lab"};
    const char *hosts[] = {"192.0.2.70", "203.0.113.8", "2001:db8::1", "2001:db9::1"};
    route_prefix routes[4];
    for (size_t i = 0; i < 4u; ++i) {
        if (!prefix_parse(cidrs[i], &routes[i])) {
            return 1;
        }
    }
    for (size_t i = 0; i < 4u; ++i) {
        ptrdiff_t match = prefix_select(hosts[i], routes, 4);
        if (match < 0) {
            return 1;
        }
        printf("%s -> %s\n", hosts[i], match == 4 ? "no route" : labels[match]);
    }
    return 0;
}
