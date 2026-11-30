#include "block.h"
#include <assert.h>
#include <string.h>

int main(void)
{
    struct reading value;
    const char boundary[] = "v1\td1_\t4294967295\t-1000000";
    assert(reading_parse(boundary, sizeof boundary - 1, &value) == 0);
    assert(strcmp(value.device, "d1_") == 0);
    assert(value.sequence == UINT32_MAX && value.millivolts == -1000000);
    const char *bad[] = {
        "v2\td1\t0\t1", "v1\t\t0\t1", "v1\ta/b\t0\t1",
        "v1\td\t4294967296\t1", "v1\td\t00\t1", "v1\td\t-1\t1",
        "v1\td\t1\t1000001", "v1\td\t1\t-0", "v1\td\t1\t+1",
        "v1\td\t1\t1\textra", "v1\td\t1\t1\r\n", "v1\td\t1\t",
        "v1\txxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\t1\t1"
    };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        assert(reading_parse(bad[i], strlen(bad[i]), &value) == -1);
        assert(value.sequence == UINT32_MAX && value.millivolts == -1000000);
        assert(strcmp(value.device, "d1_") == 0);
    }
    const char zero[] = "v1\tn\t0\t1\0BAD";
    assert(reading_parse(zero, sizeof zero - 1, &value) == -1);
    assert(reading_parse("v1\t", 3, &value) == -1);
    assert(reading_parse(NULL, 0, &value) == -1);
    return 0;
}
