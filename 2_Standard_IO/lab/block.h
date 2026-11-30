#ifndef CB_READING_IO_H
#define CB_READING_IO_H

#include <stdio.h>

/* Input is one signed decimal temperature (milli-Celsius) per LF/CRLF line.
 * Readings go to output; fixed diagnostics to errors. Returns 0 for all
 * accepted, 1 for rejected records, or -1 for I/O/argument failure (errno).
 * Streams stay open. Pass distinct blocking streams. */
int cb_filter_readings(FILE *input, FILE *output, FILE *errors);

#endif
