/* A late response belongs to recovery/drain, not to a fresh transaction. */
#include "block.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    struct at_txn transaction;
    assert(at_start(&transaction, AT_PROBE, UINT32_MAX - 10U, 25));
    assert(at_poll(&transaction, 13) == AT_WAIT);
    assert(at_poll(&transaction, 14) == AT_TIMEOUT);
    assert(at_feed(&transaction, "OK\r\n", 4, 15) == 0);
    puts("Deadline expired: recover the UART before sending a new command");
    return 0;
}
