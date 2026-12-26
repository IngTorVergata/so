// Handlers, blocked and pending signals, and system calls interrupted by a signal.
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:handler]
// The only kind of variable that is safe to share with a handler.
static volatile sig_atomic_t received;

static void handler(int sig) {
    (void)sig;
    received++; // no printf here: it is not async-signal-safe
}

static void install(int sig, int flags) {
    struct sigaction act;
    memset(&act, 0, sizeof act);
    act.sa_handler = handler;
    act.sa_flags = flags;
    sigfillset(&act.sa_mask); // while the handler runs, every other signal waits
    if (sigaction(sig, &act, NULL) == -1) {
        die("sigaction");
    }
}

// --8<-- [end:handler]

int main(void) {
    // --8<-- [start:mask]
    sigset_t block, old, pending;
    install(SIGUSR1, 0);
    sigemptyset(&block);
    sigaddset(&block, SIGUSR1);
    sigprocmask(SIG_BLOCK, &block, &old); // critical section: SIGUSR1 cannot interrupt it
    raise(SIGUSR1);
    raise(SIGUSR1); // one bit per signal: the second one is lost
    sigpending(&pending);
    printf("blocked: handler run %d times, pending %d\n", received, sigismember(&pending, SIGUSR1));
    expect(received == 0, "blocked");
    sigprocmask(SIG_SETMASK, &old, NULL); // delivered before the call returns
    printf("unblocked: handler run %d time\n", received);
    // --8<-- [end:mask]
    expect(received == 1, "two raises, one delivery");

    // --8<-- [start:eintr]
    int fd[2];
    char c;
    if (pipe(fd) == -1) {
        die("pipe");
    }
    // With SA_RESTART the read below would start again by itself, and block for ever.
    install(SIGALRM, 0);
    alarm(1);                                         // SIGALRM in one second
    if (read(fd[0], &c, 1) == -1 && errno == EINTR) { // empty pipe: it blocks until the signal
        puts("read interrupted by the alarm (EINTR)");
    }
    // --8<-- [end:eintr]
    expect(errno == EINTR && received == 2, "interrupted system call");
}
