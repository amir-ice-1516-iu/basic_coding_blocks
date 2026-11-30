#include "block.h"
#include <stdio.h>

int main(void)
{
    FILE *in = tmpfile();
    if (in == NULL)
        return 1;
    const char sample[] = "2026-01-01T00:00:00Z\tWARN\tsample_timeout\tmeter_sim\t2\n";
    const int wrote = fputs(sample, in) >= 0 && fputs(sample, in) >= 0 &&
                      fseek(in, 0, SEEK_SET) == 0;
    struct log_stats stats;
    const int parsed = wrote && log_summarize(in, &stats) == 0;
    const int closed = fclose(in);
    if (!parsed || closed != 0)
        return 1;
    const int alert = stats.timeout >= 2;
    puts(alert ? "threshold reached: emit an incident alert" : "below threshold");
    return !alert;
}
