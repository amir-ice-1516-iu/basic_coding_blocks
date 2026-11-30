#include <stdbool.h>
#include <stdio.h>

typedef struct { bool previous; } button_state;

/* Takes logical samples after physical debouncing. One action per press. */
static bool on_press(button_state *state, bool down)
{
    bool edge = down && !state->previous;
    state->previous = down;
    return edge;
}

int main(void)
{
    button_state state = {false};
    if (on_press(&state, false) || !on_press(&state, true) ||
        on_press(&state, true) || on_press(&state, false) ||
        !on_press(&state, true)) {
        return 1;
    }
    puts("Holding the button did not fire a second logical action.");
    return 0;
}
