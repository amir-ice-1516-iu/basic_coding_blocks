#include "block.h"
int interval_seconds(const char *input)
{
    if (!input || input[0] == '\0') { return -1; }
    int value = 0;
    for (unsigned i = 0; input[i] != '\0'; ++i) {
        const unsigned char c = (unsigned char)input[i];
        if (i == 4U || c < '0' || c > '9') { return -1; }
        value = value * 10 + (c - '0');
    }
    return (value >= 1 && value <= 3600) ? value : -2;
}
