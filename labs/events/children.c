// SIGCHLD: collecting the children when they end, or telling the kernel that nobody will.
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:children]
static volatile sig_atomic_t collected;

static void on_child(int sig) {
    int saved = errno;
    (void)sig;
    while (waitpid(-1, NULL, WNOHANG) > 0) { // a loop: two ends may give only one signal
        collected++;
    }
    errno = saved; // the interrupted code may be about to read it
}

static void start(int n) {
    for (int i = 0; i < n; i++) {
        if (fork() == 0) {
            _exit(0);
        }
    }
}

int main(void) {
    sigset_t block, old;
    signal(SIGCHLD, on_child);
    sigemptyset(&block);
    sigaddset(&block, SIGCHLD);
    sigprocmask(SIG_BLOCK, &block, &old);
    start(3);
    while (collected < 3) {
        sigsuspend(&old); // unblocks and sleeps in one step: no signal can slip in between
    }
    sigprocmask(SIG_SETMASK, &old, NULL);
    printf("handler: %d children collected\n", (int)collected);

    signal(SIGCHLD, SIG_IGN); // no zombies: the kernel throws the exit codes away
    start(3);
    int left = wait(NULL); // waits for all of them, then finds nothing to collect
    printf("ignored: wait returns %d, %s\n", left, strerror(errno));
    // --8<-- [end:children]
    expect(collected == 3 && left == -1 && errno == ECHILD, "children");
}
