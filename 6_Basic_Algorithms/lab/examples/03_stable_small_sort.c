#include <stdint.h>
#include <stdio.h>

struct reading { uint16_t priority; uint16_t arrival; };

static void sort(struct reading *items, size_t count)
{
    for (size_t i = 1; i < count; ++i) {
        struct reading current = items[i];
        size_t j = i;
        while (j > 0 && items[j - 1].priority > current.priority) {
            items[j] = items[j - 1];
            --j;
        }
        items[j] = current;
    }
}

int main(void)
{
    struct reading readings[] = {{4, 0}, {1, 1}, {4, 2}, {3, 3}};
    sort(readings, 4);
    const uint16_t arrival[] = {1, 3, 0, 2};
    for (size_t i = 0; i < 4; ++i)
        if (readings[i].arrival != arrival[i]) return 1;
    sort(NULL, 0);
    puts("stable insertion sort: ties keep their arrival order");
    return 0;
}
