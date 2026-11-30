#include <stdint.h>
#include <stdio.h>

enum { WINDOW = 4 };
struct mean {
    uint32_t samples[WINDOW];
    uint64_t sum;
    unsigned count, next;
};

static uint32_t sample(struct mean *m, uint32_t value)
{
    if (m->count == WINDOW) m->sum -= m->samples[m->next];
    else ++m->count;
    m->sum += value;
    m->samples[m->next] = value;
    m->next = (m->next + 1u) % WINDOW;
    return (uint32_t)(m->sum / m->count);
}

int main(void)
{
    struct mean m = {0};
    if (sample(&m, UINT32_MAX) != UINT32_MAX ||
        sample(&m, UINT32_MAX) != UINT32_MAX ||
        sample(&m, 0) != UINT32_C(2863311530) ||
        sample(&m, 0) != UINT32_C(2147483647) ||
        sample(&m, 0) != UINT32_C(1073741823)) return 1;
    puts("moving mean: bounded window and no overflow for max-size readings");
    return 0;
}
