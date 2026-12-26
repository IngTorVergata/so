// Shared by the Windows labs.
#pragma once

#include <windows.h>

#include <stdio.h>
#include <stdlib.h>

// Prints what failed and the code of GetLastError, then terminates the process.
_Noreturn static inline void die(const char *what) {
    fprintf(stderr, "%s: error %lu\n", what, (unsigned long)GetLastError());
    ExitProcess(EXIT_FAILURE);
}

// Stops the lab when a result is not the one the page explains.
static inline void expect(int condition, const char *what) {
    if (!condition) {
        fprintf(stderr, "unexpected: %s\n", what);
        ExitProcess(EXIT_FAILURE);
    }
}
