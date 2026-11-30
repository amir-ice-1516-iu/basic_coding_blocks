#include <stdbool.h>
#include <stdio.h>
#include <string.h>

enum source { DEFAULT_SOURCE, FILE_SOURCE, CLI_SOURCE };

/* NULL means unspecified; the empty string remains explicit and invalid. */
static bool select_mode(const char *cli, const char *file, enum source *from)
{
    const char *selected = cli ? cli : file ? file : "observe";
    if (strcmp(selected, "observe") != 0 && strcmp(selected, "simulate") != 0)
        return false;
    *from = cli ? CLI_SOURCE : file ? FILE_SOURCE : DEFAULT_SOURCE;
    return true;
}

int main(void)
{
    enum source from = DEFAULT_SOURCE;
    if (!select_mode(NULL, NULL, &from) || from != DEFAULT_SOURCE ||
        !select_mode(NULL, "simulate", &from) || from != FILE_SOURCE ||
        !select_mode("observe", "simulate", &from) || from != CLI_SOURCE ||
        select_mode("", "observe", &from) || from != CLI_SOURCE) return 1;
    puts("precedence: explicit CLI, then file, then conservative default");
    return 0;
}
