#include "block.h"
#include <stdio.h>
int main(void)
{
    const char line[] = "heartbeat: BROWNOUT in zone 1";
    printf("%s -> %s\n", line, triage_label(triage_ascii(line, sizeof line - 1U)));
    return 0;
}
