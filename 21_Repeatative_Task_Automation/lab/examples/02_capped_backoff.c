#include <stdio.h>

/* Limit both the number of attempts and every exponential delay. */
int main(void)
{
    const unsigned cap = 8, max_attempts = 5;
    unsigned delay = 1;
    for (unsigned attempt = 1; attempt <= max_attempts; ++attempt) {
        if (attempt == 5) {
            puts("attempt 5: simulated success");
            return 0;
        }
        printf("attempt %u: retry in %u s\n", attempt, delay);
        delay = delay > cap / 2u ? cap : 2u * delay;
    }
    return 1;
}
