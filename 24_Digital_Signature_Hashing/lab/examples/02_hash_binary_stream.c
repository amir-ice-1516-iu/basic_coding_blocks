#include "block.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *fp = tmpfile();
    if (fp == NULL)
        return 1;
    const unsigned char sample[] = {'a','\0','b'};
    unsigned char streaming[32], direct[32];
    const int ok = fwrite(sample, 1, sizeof sample, fp) == sizeof sample &&
        fseek(fp, 0, SEEK_SET) == 0 && sha256_stream(fp, streaming) == 0 &&
        sha256_bytes(sample, sizeof sample, direct) == 0 &&
        memcmp(streaming, direct, sizeof direct) == 0;
    const int closed = fclose(fp);
    if (!ok || closed != 0)
        return 1;
    char hex[65];
    sha256_to_hex(streaming, hex);
    printf("binary blob SHA-256: %s\n", hex);
    return 0;
}
