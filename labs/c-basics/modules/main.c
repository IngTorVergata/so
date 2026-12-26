// Three source files, one executable: the linker decides where each function goes.
#include <stdint.h>

#include "../../common.h"

// --8<-- [start:main]
int function_a(int x); // defined in other files: the linker will find them
int function_b(int x);

int main(void) {
    printf("25 %% VALUE: %d in a.c, %d in b.c\n", function_a(25), function_b(25));
    printf("%s comes first in the executable\n",
           (uintptr_t)function_a < (uintptr_t)function_b ? "function_a" : "function_b");
    // --8<-- [end:main]
    expect(function_a(25) == 5 && function_b(25) == 1, "each file has its own VALUE");
}
