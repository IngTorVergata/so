// alarm sends SIGALRM once: to be woken up regularly, the handler sets it again.
#include <signal.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:alarm]
static volatile sig_atomic_t ticks;

static void wake_up(int sig) {
    (void)sig;
    ticks++;
    alarm(1); // async-signal-safe, so it is allowed here
}

int main(void) {
    signal(SIGALRM, wake_up);
    alarm(1);
    for (int i = 1; i <= 2; i++) {
        pause(); // sleeps, without using the CPU, until a handler has run
        printf("second %d: awake\n", ticks);
    }
    printf("still %u second to the next one, cancelled\n", alarm(0)); // 0: no more alarms
    // --8<-- [end:alarm]
    expect(ticks == 2, "two ticks");
}
