// Thread-local storage: one name, a different address in every thread, found through a register.
#include <pthread.h>

#include "../common.h"

// --8<-- [start:segments]
static __thread int mine = 4; // x86-64: the compiler writes %fs:offset
static int ours = 4;          // an ordinary address, the same for everybody

// The store that `*to = value` becomes: on x86-64 through the segment ds, whose base is 0.
static void store(int *to, int value) {
#if defined __x86_64__
    __asm__ volatile("movl %1, %%ds:(%0)" : : "r"(to), "r"(value) : "memory");
#elif defined __aarch64__
    __asm__ volatile("str %w1, [%0]" : : "r"(to), "r"(value) : "memory");
#else
    *to = value;
#endif
}

static void *other(void *address_in_main) {
    printf("is mine at the same address as in main? %s\n", &mine == address_in_main ? "yes" : "no");
    store(&mine, 16);
    store(&ours, 16);
    return NULL;
}

int main(void) {
    pthread_t t;
    if (pthread_create(&t, NULL, other, &mine) != 0) {
        die("pthread_create");
    }
    pthread_join(t, NULL);
    printf("in main afterwards: mine %d, ours %d\n", mine, ours);
    // --8<-- [end:segments]
    expect(mine == 4 && ours == 16, "one instance for every thread");
}
