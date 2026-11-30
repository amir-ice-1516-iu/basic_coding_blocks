#ifndef LAB_TEXT_TRIAGE_H
#define LAB_TEXT_TRIAGE_H
#include <stddef.h>
enum triage_tag { TRIAGE_UNKNOWN, TRIAGE_ROUTINE, TRIAGE_POWER, TRIAGE_THERMAL, TRIAGE_INVALID };
/* Token boundaries: non-ASCII bytes, punctuation and digits separate words.
 * Temperature/power rules override routine; temperature is highest priority.
 * Negative language and Unicode are outside this API. */
enum triage_tag triage_ascii(const char *text, size_t length);
const char *triage_label(enum triage_tag tag);
#endif
