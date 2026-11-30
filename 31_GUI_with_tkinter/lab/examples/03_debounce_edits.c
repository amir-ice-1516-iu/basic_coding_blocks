/* Restart the debounce timer on each edit; only the quiet change commits. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
struct debounce { uint32_t edited_at; int armed; };
static void kick(struct debounce *d, uint32_t now)
{
    *d = (struct debounce){now, 1};
}
static int take(struct debounce *d, uint32_t now)
{
    if (!d->armed || (uint32_t)(now - d->edited_at) < 250U) { return 0; }
    d->armed = 0;
    return 1;
}
int main(void)
{
    struct debounce edit = {0};
    kick(&edit, UINT32_MAX - 50U);
    assert(!take(&edit, 90));
    kick(&edit, 95);
    assert(!take(&edit, 344) && take(&edit, 345) && !take(&edit, 346));
    puts("One UI update after 250 ms of quiet");
    return 0;
}
