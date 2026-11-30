#include "block.h"
#include <stdio.h>

int main(void)
{
    uint16_t updated, rate;
    if (!cb_field_set(UINT16_C(0xA50F), 4, 3, 5, &updated) ||
        !cb_field_get(updated, 4, 3, &rate)) return 1;
    printf("0xA50F -> 0x%04X (rate %u)\n", (unsigned)updated, (unsigned)rate);
    return 0;
}
