#include "block.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    route_prefix routes[5];
    assert(prefix_parse("192.0.2.64/26", &routes[0]));
    assert(prefix_parse("192.0.2.0/24", &routes[1]));
    assert(prefix_parse("0.0.0.0/0", &routes[2]));
    assert(prefix_parse("2001:db8::/32", &routes[3]));
    assert(prefix_parse("2001:db8::1/128", &routes[4]));
    assert(prefix_select("192.0.2.63", routes, 5) == 1);
    assert(prefix_select("192.0.2.64", routes, 5) == 0);
    assert(prefix_select("192.0.2.127", routes, 5) == 0);
    assert(prefix_select("192.0.2.128", routes, 5) == 1);
    assert(prefix_select("203.0.113.3", routes, 5) == 2);
    assert(prefix_select("2001:db8::1", routes, 5) == 4);
    assert(prefix_select("2001:db8::2", routes, 5) == 3);
    assert(prefix_select("2001:db9::1", routes, 5) == 5);
    assert(prefix_select("bogus", routes, 5) == -1);
    assert(!prefix_parse("192.0.2.1/24", &routes[0]));
    assert(!prefix_parse("::/129", &routes[0]));
    assert(!prefix_parse("::/-1", &routes[0]));
    assert(!prefix_parse("::", &routes[0]));
    assert(prefix_select("192.0.2.64", routes, 5) == 0);
    puts("prefix selection tests passed");
    return 0;
}
