#include "block.h"
#include <assert.h>

int main(void)
{
    FILE *in = tmpfile();
    assert(in != NULL);
    for (unsigned i = 0; i < 2000; ++i)
        assert(fputc('x', in) != EOF);
    assert(fputs("\n2026-01-01T00:00:00Z\tINFO\tsample_ok\tmeter_sim\t1\n", in) >= 0);
    assert(fputs("2026-01-01T00:00:00Z\tINFO\tsample_ok\tmeter_sim\t01\n", in) >= 0);
    assert(fputs("2026-01-01T00:00:00Z\tWARN\tsample_ok\tmeter_sim\t1\n", in) >= 0);
    assert(fputs("2026-01-01T00:00:00Z\tERROR\tsample_failed\tmeter_sim\t1001\n", in) >= 0);
    assert(fputc(0, in) == 0 && fputc('\n', in) != EOF);
    assert(fputs("\n2026-01-01T00:00:00Z\tERROR\tsample_failed\tmeter_sim\t1000", in) >= 0);
    rewind(in);
    struct log_stats result;
    assert(log_summarize(in, &result) == 0);
    assert(result.ok == 1 && result.timeout == 0 && result.failed == 1 && result.malformed == 6);
    assert(log_summarize(in, &result) == 0);
    assert(result.ok == 0 && result.timeout == 0 && result.failed == 0 && result.malformed == 0);
    assert(fclose(in) == 0);
    return 0;
}
