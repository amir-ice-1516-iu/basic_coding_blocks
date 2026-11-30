#ifndef LAB_TK_INTERVAL_H
#define LAB_TK_INTERVAL_H
/* Accept 1–4 ASCII decimal digits and range 1..3600 seconds.
 * FFI convenience: positive value is valid, -1 is syntax, -2 is range.
 * Requires a NUL-terminated string; NULL is a syntax error. */
int interval_seconds(const char *input);
#endif
