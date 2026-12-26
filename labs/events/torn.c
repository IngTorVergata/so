// A handler that runs between two assignments sees half an update.
#include <signal.h>

#include "../common.h"

// --8<-- [start:torn]
static volatile sig_atomic_t a, b; // they must always be equal
static volatile sig_atomic_t seen_a, seen_b;

static void look(int sig) {
    (void)sig;
    seen_a = a;
    seen_b = b;
}

static void update(int value) {
    a = value;
    raise(SIGUSR1); // the worst moment, on purpose: in reality it comes when it likes
    b = value;
}

int main(void) {
    sigset_t block, old;
    signal(SIGUSR1, look);

    update(7);
    printf("unprotected: the handler saw a = %d, b = %d\n", (int)seen_a, (int)seen_b);
    int torn = seen_a != seen_b;

    sigemptyset(&block);
    sigaddset(&block, SIGUSR1);
    sigprocmask(SIG_BLOCK, &block, &old);
    update(8); // the signal waits
    sigprocmask(SIG_SETMASK, &old, NULL);
    printf("blocked:     the handler saw a = %d, b = %d\n", (int)seen_a, (int)seen_b);
    // --8<-- [end:torn]
    expect(torn && seen_a == 8 && seen_b == 8, "half an update, then a whole one");
}
