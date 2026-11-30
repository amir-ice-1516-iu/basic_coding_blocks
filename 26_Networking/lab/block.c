#include "block.h"
#include <arpa/inet.h>
#include <stdint.h>
#include <string.h>

static int parse_host(const char *text, unsigned char bytes[16])
{
    if (inet_pton(AF_INET, text, bytes) == 1) {
        return AF_INET;
    }
    if (inet_pton(AF_INET6, text, bytes) == 1) {
        return AF_INET6;
    }
    return 0;
}

static unsigned int bits_for(int family)
{
    return family == AF_INET ? 32u : (family == AF_INET6 ? 128u : 0u);
}

static int canonical(const unsigned char *bytes, unsigned int prefix, unsigned int bits)
{
    for (unsigned int i = prefix; i < bits; ++i) {
        if ((bytes[i / 8u] & (0x80u >> (i % 8u))) != 0u) {
            return 0;
        }
    }
    return 1;
}

int prefix_parse(const char *cidr, route_prefix *out)
{
    char address[INET6_ADDRSTRLEN];
    const char *slash;
    size_t size;
    route_prefix parsed = {0};
    if (cidr == NULL || out == NULL || (slash = strchr(cidr, '/')) == NULL) {
        return 0;
    }
    size = (size_t)(slash - cidr);
    if (size == 0u || size >= sizeof address || slash[1] == '\0') {
        return 0;
    }
    memcpy(address, cidr, size);
    address[size] = '\0';
    parsed.family = parse_host(address, parsed.bytes);
    unsigned int bits = bits_for(parsed.family);
    if (bits == 0u) {
        return 0;
    }
    for (const char *q = slash + 1; *q != '\0'; ++q) {
        if (*q < '0' || *q > '9') {
            return 0;
        }
        parsed.prefix = parsed.prefix * 10u + (unsigned int)(*q - '0');
        if (parsed.prefix > bits) {
            return 0;
        }
    }
    if (!canonical(parsed.bytes, parsed.prefix, bits)) {
        return 0;
    }
    *out = parsed;
    return 1;
}

static int matches(const unsigned char *host, const route_prefix *route)
{
    size_t complete = route->prefix / 8u;
    unsigned int remaining = route->prefix % 8u;
    if (memcmp(host, route->bytes, complete) != 0) {
        return 0;
    }
    if (remaining == 0u) {
        return 1;
    }
    unsigned int mask = (0xffu << (8u - remaining)) & 0xffu;
    return ((unsigned int)(host[complete] ^ route->bytes[complete]) & mask) == 0u;
}

ptrdiff_t prefix_select(const char *host, const route_prefix *table, size_t length)
{
    unsigned char address[16];
    size_t best = length;
    int family;
    if (host == NULL || (length != 0u && table == NULL) ||
        length > (size_t)PTRDIFF_MAX || (family = parse_host(host, address)) == 0) {
        return -1;
    }
    for (size_t i = 0; i < length; ++i) {
        unsigned int bits = bits_for(table[i].family);
        if (bits == 0u || table[i].prefix > bits) {
            return -1;
        }
        if (table[i].family == family && matches(address, &table[i]) &&
            (best == length || table[i].prefix > table[best].prefix)) {
            best = i;
        }
    }
    return (ptrdiff_t)best;
}
