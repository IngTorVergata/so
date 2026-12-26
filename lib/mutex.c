#include "mutex.h"

const char *const protocol_name[PROTOCOLS] = {"turn",     "check-then-set", "set-then-check",
                                              "back-off", "dekker",         "peterson"};

enum {
    REST,
    CRITICAL = 9
}; // program counters shared by all protocols; the others are steps of the entry code

typedef struct {
    int pc[2], flag[2], turn;
} state_t;

// --8<-- [start:step]
// One atomic step (a single read or write of shared memory) of process `me` in state `s`.
static state_t step(state_t s, int me, protocol_t p) {
    int other = 1 - me, *pc = &s.pc[me];
    if (*pc == CRITICAL) { // leave: give the turn away, lower the flag
        if (p == TURN || p == DEKKER) {
            s.turn = other;
        }
        s.flag[me] = 0;
        *pc = REST;
        return s;
    }
    switch (p) {
    case TURN: // first attempt: strict alternation
        *pc = s.turn == me ? CRITICAL : 1;
        break;
    case CHECK_THEN_SET: // second attempt: look at the other's flag, then raise mine
        if (*pc == 2) {
            s.flag[me] = 1;
            *pc = CRITICAL;
        } else {
            *pc = s.flag[other] ? 1 : 2;
        }
        break;
    case SET_THEN_CHECK: // third attempt: raise mine, then look
        if (*pc == REST) {
            s.flag[me] = 1;
            *pc = 1;
        } else if (!s.flag[other]) {
            *pc = CRITICAL;
        }
        break;
    case BACK_OFF: // fourth attempt: while the other's flag is up, lower mine and retry
        if (*pc == REST || *pc == 2) {
            s.flag[me] = 1;
            *pc = 1;
        } else if (!s.flag[other]) {
            *pc = CRITICAL;
        } else {
            s.flag[me] = 0;
            *pc = 2;
        }
        break;
    case DEKKER: // the flags as above, but only who does not have the turn backs off
        if (*pc == REST || *pc == 5) {
            s.flag[me] = 1;
            *pc = 1;
        } else if (*pc == 1) {
            *pc = s.flag[other] ? 2 : CRITICAL;
        } else if (*pc == 2) {
            *pc = s.turn == me ? 1 : 3;
        } else if (*pc == 3) {
            s.flag[me] = 0;
            *pc = 4;
        } else if (*pc == 4) {
            *pc = s.turn == me ? 5 : 4;
        }
        break;
    case PETERSON:
        if (*pc == REST) {
            s.flag[me] = 1;
            *pc = 1;
        } else if (*pc == 1) {
            s.turn = other;
            *pc = 2;
        } else if (*pc == 2) {
            *pc = s.flag[other] ? 3 : CRITICAL;
        } else {
            *pc = s.turn == me ? CRITICAL : 2;
        }
        break;
    default:
        break;
    }
    return s;
}

// --8<-- [end:step]

#define STATES (10 * 10 * 2 * 2 * 2)

static int code(state_t s) {
    return (((s.pc[0] * 10 + s.pc[1]) * 2 + s.flag[0]) * 2 + s.flag[1]) * 2 + s.turn;
}

// Marks in seen[] every state reachable from `from`; process `parked` (or -1) never moves.
static void visit(state_t from, protocol_t p, int parked, unsigned char seen[STATES],
                  state_t list[STATES], int *n) {
    for (int i = 0; i < STATES; i++) {
        seen[i] = 0;
    }
    *n = 0;
    list[(*n)++] = from;
    seen[code(from)] = 1;
    for (int i = 0; i < *n; i++) {
        for (int me = 0; me < 2; me++) {
            state_t next = step(list[i], me, p);
            if (me != parked && !seen[code(next)]) {
                seen[code(next)] = 1;
                list[(*n)++] = next;
            }
        }
    }
}

static int someone_enters(state_t from, protocol_t p, int parked) {
    unsigned char seen[STATES];
    state_t list[STATES];
    int n;
    visit(from, p, parked, seen, list, &n);
    for (int i = 0; i < n; i++) {
        for (int me = 0; me < 2; me++) {
            if (me != parked && list[i].pc[me] == CRITICAL) {
                return 1;
            }
        }
    }
    return 0;
}

verdict_t explore(protocol_t p) {
    unsigned char seen[STATES];
    state_t all[STATES];
    verdict_t v = {0};
    visit((state_t){0}, p, -1, seen, all, &v.states);
    for (int i = 0; i < v.states; i++) {
        v.violation |= all[i].pc[0] == CRITICAL && all[i].pc[1] == CRITICAL;
        v.deadlock |= !someone_enters(all[i], p, -1);
        for (int me = 0; me < 2; me++) { // the other is resting, for good: can I still enter?
            if (all[i].pc[1 - me] == REST) {
                v.lockout |= !someone_enters(all[i], p, 1 - me);
            }
        }
    }
    return v;
}
