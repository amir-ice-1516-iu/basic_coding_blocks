#ifndef C_BLOCKS_ROUTE_H
#define C_BLOCKS_ROUTE_H
#include <stddef.h>

typedef struct {
    int family;
    unsigned int prefix;
    unsigned char bytes[16];
} route_prefix;

/* Input must explicitly include /prefix and have zero host bits. */
int prefix_parse(const char *cidr, route_prefix *out);
/* Returns selected table index, table length for no match, or -1 on invalid input. */
ptrdiff_t prefix_select(const char *host, const route_prefix *table, size_t length);
#endif
