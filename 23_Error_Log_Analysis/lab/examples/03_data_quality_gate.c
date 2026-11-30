#include "block.h"
#include <stdio.h>

int main(void)
{
    FILE *in = tmpfile();
    if (in == NULL)
        return 1;
    struct log_stats s;
    const int parsed = fputs("malformed\n", in) >= 0 &&
        fseek(in, 0, SEEK_SET) == 0 && log_summarize(in, &s) == 0;
    const int closed = fclose(in);
    if (!parsed || closed != 0)
        return 1;
    /* Reject bad input before changing alert state; no records is not a failure rate. */
    if (s.malformed != 0 && s.ok == 0 && s.timeout == 0 && s.failed == 0) {
        puts("data unavailable: every record was rejected");
        return 0;
    }
    return 1;
}
