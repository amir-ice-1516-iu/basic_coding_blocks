#include "block.h"
#include <stdio.h>

int main(void)
{
    struct stock reserve;
    if (stock_init(&reserve, 2) != 0) return 1;
    unsigned accepted = 0;
    int error = 0;
    for (int i = 0; i < 3; ++i) {
        bool granted;
        if (stock_take(&reserve, 1, &granted) != 0) { error = 1; break; }
        if (granted) ++accepted;
    }
    size_t left = 0;
    if (stock_remaining(&reserve, &left) != 0) error = 1;
    if (stock_destroy(&reserve) != 0) error = 1;
    if (error == 0) printf("accepted=%u remaining=%zu\n", accepted, left);
    return error;
}
