#include "block.h"
#include <string.h>
static unsigned char ascii_fold(unsigned char c)
{
    return c >= 'A' && c <= 'Z' ? (unsigned char)(c + ('a' - 'A')) : c;
}
static int is_letter(unsigned char c)
{
    c = ascii_fold(c);
    return c >= 'a' && c <= 'z';
}
static int word_equal(const char *word, size_t length, const char *keyword)
{
    if (length != strlen(keyword)) { return 0; }
    for (size_t i = 0; i < length; ++i) {
        if (ascii_fold((unsigned char)word[i]) != (unsigned char)keyword[i]) { return 0; }
    }
    return 1;
}
enum triage_tag triage_ascii(const char *text, size_t length)
{
    if (!text && length != 0U) { return TRIAGE_INVALID; }
    enum triage_tag result = TRIAGE_UNKNOWN;
    size_t i = 0;
    while (i < length) {
        if (!is_letter((unsigned char)text[i])) { ++i; continue; }
        const size_t first = i;
        while (i < length && is_letter((unsigned char)text[i])) { ++i; }
        const size_t n = i - first;
        if (word_equal(text + first, n, "overheat")) { return TRIAGE_THERMAL; }
        if (word_equal(text + first, n, "brownout")) { result = TRIAGE_POWER; }
        if (result == TRIAGE_UNKNOWN && word_equal(text + first, n, "heartbeat")) {
            result = TRIAGE_ROUTINE;
        }
    }
    return result;
}
const char *triage_label(enum triage_tag tag)
{
    switch (tag) {
    case TRIAGE_UNKNOWN: return "unknown";
    case TRIAGE_ROUTINE: return "routine";
    case TRIAGE_POWER: return "power";
    case TRIAGE_THERMAL: return "thermal";
    default: return "invalid";
    }
}
