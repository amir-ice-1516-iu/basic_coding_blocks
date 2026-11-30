#include "block.h"

int main(void)
{
    if (log_write(stdout, LOG_SAMPLE_TIMEOUT, "meter_sim", 2, 1767225600) != 0)
        return 1;
    return fflush(stdout) != 0;
}
