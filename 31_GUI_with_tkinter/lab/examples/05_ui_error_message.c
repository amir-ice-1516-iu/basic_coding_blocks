/* Convert native return codes into UI copy instead of exposing magic numbers. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const char *explain(int result)
{
    if (result > 0) { return "Saved"; }
    if (result == -1) { return "Enter decimal seconds (digits only)."; }
    if (result == -2) { return "Choose a value from 1 to 3600 seconds."; }
    return "Could not save the setting.";
}
int main(void)
{
    assert(strcmp(explain(interval_seconds("30")), "Saved") == 0);
    assert(strstr(explain(interval_seconds("abc")), "digits"));
    assert(strstr(explain(interval_seconds("0")), "3600"));
    puts(explain(interval_seconds("3700")));
    return 0;
}
