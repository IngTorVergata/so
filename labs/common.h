// Shared by the UNIX labs: every system call can fail, and a program that goes on anyway is a bug.
#pragma once

#include <stdio.h>
#include <stdlib.h>

// --8<-- [start:die]
// Prints what failed and why (from errno), then terminates the process.
_Noreturn static inline void die(const char *what) {
    perror(what);
    exit(EXIT_FAILURE);
}

// --8<-- [end:die]

// Stops the lab when a result is not the one the page explains.
static inline void expect(int condition, const char *what) {
    if (!condition) {
        fprintf(stderr, "unexpected: %s\n", what);
        exit(EXIT_FAILURE);
    }
}
