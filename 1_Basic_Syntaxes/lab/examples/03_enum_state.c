#include <stdbool.h>
#include <stdio.h>

enum cb_state { IDLE, ACTIVE, FAULT };
enum cb_event { START, STOP, BAD_READING, ACKNOWLEDGE };

static bool transition(enum cb_state *state, enum cb_event input)
{
    if (!state || (*state != IDLE && *state != ACTIVE && *state != FAULT))
        return false;
    if (input == BAD_READING) { *state = FAULT; return true; }
    switch (*state) {
    case IDLE: if (input == START) { *state = ACTIVE; return true; } break;
    case ACTIVE: if (input == STOP) { *state = IDLE; return true; } break;
    case FAULT: if (input == ACKNOWLEDGE) { *state = IDLE; return true; } break;
    }
    return false;
}

int main(void)
{
    enum cb_state state = IDLE;
    if (transition(&state, STOP) || !transition(&state, START) || state != ACTIVE ||
        !transition(&state, BAD_READING) || transition(&state, START) ||
        state != FAULT || !transition(&state, ACKNOWLEDGE) || state != IDLE) return 1;
    puts("enum state: acknowledge fault before another start");
    return 0;
}
