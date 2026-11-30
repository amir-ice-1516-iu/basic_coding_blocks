#include <stdio.h>
#include <string.h>

static int status_action(void) { return puts("status: simulated online") < 0 ? 3 : 0; }
static int version_action(void) { return puts("version: 1") < 0 ? 3 : 0; }

static int dispatch(const char *name)
{
    struct command { const char *name; int (*run)(void); };
    static const struct command table[] = {
        {"status", status_action}, {"version", version_action}
    };
    for (size_t i = 0; i < sizeof(table) / sizeof(table[0]); ++i)
        if (strcmp(name, table[i].name) == 0) return table[i].run();
    return 2;
}

int main(void)
{
    return dispatch("status") == 0 && dispatch("version") == 0 &&
           dispatch("unknown") == 2 ? 0 : 1;
}
