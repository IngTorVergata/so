// Arguments and environment: strings that execve puts on the stack before main starts.
#include <string.h>

#include "../common.h"

// --8<-- [start:env]
int main(int argc, char *argv[]) {
    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = %s\n", i, argv[i]);
    }
    expect(argv[argc] == NULL, "argv ends with NULL");

    const char *path = getenv("PATH"); // NULL if the variable does not exist
    printf("PATH is %s\n", path ? "set" : "not set");

    if (setenv("COURSE", "so", 1) == -1) { // 1: overwrite if it exists
        die("setenv");
    }
    printf("COURSE = %s\n", getenv("COURSE"));
    unsetenv("COURSE");
    expect(getenv("COURSE") == NULL, "variable removed");
}

// --8<-- [end:env]
