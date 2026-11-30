#include "block.h"
#include <stdio.h>
#include <string.h>

/* Keep successful samples out of a production warnings-only sink. */
static int warn_only(FILE *out, enum log_event event, unsigned attempt)
{
    if (event == LOG_SAMPLE_OK)
        return 0;
    return log_write(out, event, "meter_sim", attempt, 1767225600);
}

int main(void)
{
    FILE *out = tmpfile();
    if (out == NULL)
        return 1;
    const int wrote = warn_only(out, LOG_SAMPLE_OK, 1) == 0 &&
                      warn_only(out, LOG_SAMPLE_TIMEOUT, 2) == 0 &&
                      fseek(out, 0, SEEK_SET) == 0;
    char line[96];
    const int valid = wrote && fgets(line, sizeof line, out) != NULL &&
                      strstr(line, "\tWARN\t") != NULL && fgetc(out) == EOF && !ferror(out);
    if (valid)
        fputs(line, stdout);
    return fclose(out) != 0 || !valid;
}
