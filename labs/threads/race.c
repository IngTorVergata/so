// Two threads increment the same variable: without synchronisation some increments are lost.
#include <pthread.h>
#include <stdatomic.h>

#include "../common.h"

// --8<-- [start:race]
enum { TIMES = 1000000 };

static volatile int plain; // volatile: every increment really is a read, an addition and a write
static atomic_int atomic;  // here the three steps are one indivisible operation

static void *increment(void *arg) {
    (void)arg;
    for (int i = 0; i < TIMES; i++) {
        plain++;
        atomic_fetch_add(&atomic, 1);
    }
    return NULL;
}

// --8<-- [end:race]

int main(void) {
    pthread_t a, b;
    if (pthread_create(&a, NULL, increment, NULL) || pthread_create(&b, NULL, increment, NULL)) {
        die("pthread_create");
    }
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("expected %d, plain %d, atomic %d\n", 2 * TIMES, plain, atomic);
    expect(atomic == 2 * TIMES, "atomic increments");
}
