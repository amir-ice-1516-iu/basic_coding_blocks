#include "block.h"
#include <stdio.h>

int main(void)
{
    const char demo[] = "fictional-lab-sample";
    unsigned char record[C_BLOCKS_PASSWORD_RECORD_SIZE];
    if (password_record(demo, sizeof demo - 1, record) == 0) {
        fputs("scrypt or system RNG unavailable\n", stderr);
        return 1;
    }
    password_result correct = password_check(demo, sizeof demo - 1, record, sizeof record);
    password_result incorrect = password_check("other", 5, record, sizeof record);
    if (correct == PASSWORD_ERROR || incorrect == PASSWORD_ERROR) {
        fputs("scrypt verification unavailable\n", stderr);
        return 1;
    }
    printf("Correct input: %s\n", correct == PASSWORD_MATCH ? "matches" : "rejected");
    printf("Different input: %s\n", incorrect == PASSWORD_MATCH ? "matches" : "rejected");
    return correct != PASSWORD_MATCH || incorrect != PASSWORD_NO_MATCH;
}
