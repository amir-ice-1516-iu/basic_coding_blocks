#include "block.h"
#include <stdio.h>
int main(void)
{
    const char *cases[] = {"30", "0", "30ms", "3601"};
    for (unsigned i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        printf("%s -> %d\n", cases[i], interval_seconds(cases[i]));
    }
    return 0;
}
