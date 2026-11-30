/* Feeding a byte stream in chunks must not change the terminal outcome. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    const char reply[] = "\r\nRING\r\nOK\r\n";
    for (size_t split = 0; split < sizeof reply; ++split) {
        struct at_txn transaction;
        assert(at_start(&transaction, AT_PROBE, 100, 200));
        (void)at_feed(&transaction, reply, split, 110);
        (void)at_feed(&transaction, reply + split, strlen(reply) - split, 111);
        assert(at_poll(&transaction, 112) == AT_OK);
    }
    puts("Probe succeeds across all tested byte splits");
    return 0;
}
