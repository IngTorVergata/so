// Pointer arithmetic counts in elements, not in bytes; an array name is an address, not a variable.
#include <stddef.h>

#include "../common.h"

// --8<-- [start:pointers]
typedef struct {
    int x;
    double y;
} entry_t;

int main(void) {
    int v[4] = {10, 20, 30, 40};
    int *p = v; // same as &v[0]
    double d[2] = {0};

    printf("v[2] = %d, *(p + 2) = %d\n", v[2], *(p + 2));
    printf("p + 1 is %td bytes after p\n", (char *)(p + 1) - (char *)p);
    printf("d + 1 is %td bytes after d\n", (char *)(d + 1) - (char *)d);
    printf("sizeof v = %zu, sizeof p = %zu\n", sizeof v, sizeof p);

    entry_t e = {.x = 1, .y = 2.5}, *q = &e;
    q->x = 7; // same as (*q).x
    printf("e.x = %d, y starts at byte %zu of %zu\n", e.x, offsetof(entry_t, y), sizeof(entry_t));
    // --8<-- [end:pointers]
    expect(v[2] == *(p + 2) && (char *)(p + 1) - (char *)p == sizeof(int), "pointer arithmetic");
}
