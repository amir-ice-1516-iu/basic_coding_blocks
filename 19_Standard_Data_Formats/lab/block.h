#ifndef BCB_READING_TSV_H
#define BCB_READING_TSV_H
#include <stddef.h>
#include <stdint.h>

struct reading {
    char device[33];
    uint32_t sequence;
    int32_t millivolts;
};

/* Accept one ASCII TSV record: v1<TAB>device<TAB>seq<TAB>mV[<LF>].
   0 on success, -1 on invalid input; on failure *out is unchanged. */
int reading_parse(const char *bytes, size_t len, struct reading *out);

#endif
