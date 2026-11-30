/* Match whole delimited identifiers without treating "faulty" as "fault". */
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int has_field(const char *line, size_t n, const char *key)
{
    const size_t want = strlen(key);
    for (size_t from = 0, i = 0; i <= n; ++i) {
        if (i != n && line[i] != ',') { continue; }
        if (i - from == want && memcmp(line + from, key, want) == 0) { return 1; }
        if (i == n) { break; }
        from = i + 1U;
    }
    return 0;
}
int main(void)
{
    const char line[] = "ok,faulty,fault,night";
    assert(has_field(line, sizeof line - 1U, "fault"));
    assert(!has_field(line, sizeof line - 1U, "faulty2"));
    puts("Matched exact field: fault");
    return 0;
}
