// Where the compiler, the loader and malloc put things: text, data, bss, heap, stack.
#include <stdint.h>

#include "../common.h"

// --8<-- [start:map]
int initialised = 10; // data
char zeroed[1024];    // bss: the executable stores only its size

static void show(const char *what, const void *address) {
    printf("%-22s %p\n", what, address);
}

__attribute__((noinline)) static void function(int depth) {
    int x = depth; // stack: one x for every activation
    show(depth ? "stack, inner call" : "stack, outer call", &x);
    if (depth == 0) {
        function(1);
    }
}

int main(void) {
    int *heap = malloc(sizeof *heap);
    if (heap == NULL) {
        die("malloc");
    }
    show("text   (main)", (const void *)(uintptr_t)main);
    show("data   (initialised)", &initialised);
    show("bss    (zeroed)", zeroed);
    show("heap   (malloc)", heap);
    function(0);
    free(heap);
}

// --8<-- [end:map]
