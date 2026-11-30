#include <stdbool.h>
#include <stdio.h>
#include <string.h>

/* Refuse accidental filename-as-option. The caller decides path policy. */
static const char *target_name(size_t count, const char *const args[])
{
    if (count == 2 && strcmp(args[0], "--") == 0 && args[1][0])
        return args[1];
    if (count == 1 && args[0][0] && args[0][0] != '-')
        return args[0];
    return NULL;
}

int main(void)
{
    const char *safe[] = {"--", "-device.log"};
    const char *unsafe[] = {"-device.log"};
    const char *plain[] = {"device.log"};
    const char *escaped = target_name(2, safe);
    if (!escaped || strcmp(escaped, "-device.log") != 0 || target_name(1, unsafe) ||
        !target_name(1, plain) || target_name(0, plain)) return 1;
    puts("option terminator: a dash-prefixed filename needs explicit separation");
    return 0;
}
