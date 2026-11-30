/* Re-encode validated data into the one canonical transmit representation. */
#include "block.h"
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const char input[] = "v1\tunit-1\t8\t-72";
    char encoded[64];
    struct reading r;
    if (reading_parse(input, sizeof input - 1, &r) != 0)
        return 1;
    int n = snprintf(encoded, sizeof encoded, "v1\t%s\t%" PRIu32 "\t%" PRId32 "\n",
                     r.device, r.sequence, r.millivolts);
    if (n < 0 || (size_t)n >= sizeof encoded || strncmp(encoded, input, sizeof input - 1) != 0)
        return 1;
    return fputs(encoded, stdout) == EOF;
}
