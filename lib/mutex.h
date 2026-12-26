// Part 7 - tries every interleaving of two processes that want the same critical section with
// software only.
#pragma once

typedef enum {
    TURN,
    CHECK_THEN_SET,
    SET_THEN_CHECK,
    BACK_OFF,
    DEKKER,
    PETERSON,
    PROTOCOLS
} protocol_t;

typedef struct {
    int states;    // reachable states
    int violation; // both can be inside together
    int deadlock;  // a state from which nobody ever enters again, whatever the scheduler does
    int lockout;   // a process may have to wait for another that has no interest in entering
} verdict_t;

extern const char *const protocol_name[PROTOCOLS];
verdict_t explore(protocol_t p);
