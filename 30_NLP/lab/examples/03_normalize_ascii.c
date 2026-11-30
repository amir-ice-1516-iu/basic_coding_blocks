/* Normalize as a bounded, locale-independent dedup key. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int normalize(char *out, size_t cap, const char *in)
{
    size_t n = 0;
    int separator = 0;
    if (!cap) { return 0; }
    for (; *in; ++in) {
        unsigned char c = (unsigned char)*in;
        if (c == ' ' || c == '\t') { separator = n != 0U; continue; }
        if (c < 32U || c > 126U || cap - n <= 1U + (size_t)separator) {
            out[0] = '\0';
            return 0;
        }
        if (separator) { out[n++] = ' '; separator = 0; }
        if (c >= 'A' && c <= 'Z') { c = (unsigned char)(c + 'a' - 'A'); }
        out[n++] = (char)c;
    }
    out[n] = '\0';
    return 1;
}
int main(void)
{
    char key[24];
    assert(normalize(key, sizeof key, " SENSOR\t Fault  "));
    assert(strcmp(key, "sensor fault") == 0);
    puts(key);
    assert(!normalize(key, 4, "sensor fault") && !key[0]);
    assert(!normalize(key, sizeof key, "sensor\nfault"));
    return 0;
}
