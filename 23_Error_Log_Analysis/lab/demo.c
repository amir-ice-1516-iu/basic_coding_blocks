#include "block.h"
#include <inttypes.h>

int main(int argc, char **argv)
{
    if (argc > 2) {
        fputs("usage: log-demo [path-to-tsv]\n", stderr);
        return 2;
    }
    FILE *stream = argc == 2 ? fopen(argv[1], "rb") : tmpfile();
    if (stream == NULL)
        return 1;
    if (argc == 1) {
        if (fputs("2026-01-01T00:00:00Z\tINFO\tsample_ok\tmeter_sim\t1\nbad\n"
                  "2026-01-01T00:00:01Z\tWARN\tsample_timeout\tmeter_sim\t2\n", stream) == EOF ||
            fseek(stream, 0, SEEK_SET) != 0) {
            fclose(stream);
            return 1;
        }
    }
    struct log_stats result;
    const int e = log_summarize(stream, &result);
    const int closed = fclose(stream);
    if (e != 0 || closed != 0)
        return 1;
    printf("ok=%" PRIu64 " timeout=%" PRIu64 " failed=%" PRIu64
           " rejected=%" PRIu64 "\n", result.ok, result.timeout, result.failed, result.malformed);
    return 0;
}
