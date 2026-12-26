// Handlers belong to the process, masks to each thread: who runs the handler?
#include <pthread.h>
#include <signal.h>

#include "../common.h"

// --8<-- [start:threads]
static volatile sig_atomic_t by_a, by_b;
static __thread int name;

static void handler_a(int sig) {
    (void)sig;
    by_a = name;
}

static void handler_b(int sig) {
    (void)sig;
    by_b = name;
}

static void *thread(void *arg) {
    sigset_t block, old;
    name = *(int *)arg;
    sigemptyset(&block);
    sigaddset(&block, SIGUSR1);
    pthread_sigmask(SIG_BLOCK, &block, &old);           // only for this thread
    signal(SIGUSR1, name == 1 ? handler_a : handler_b); // for the whole process: the last one wins
    return arg;
}

int main(void) {
    int names[] = {1, 2};
    pthread_t t;
    for (int i = 0; i < 2; i++) { // one after the other
        if (pthread_create(&t, NULL, thread, &names[i]) != 0) {
            die("pthread_create");
        }
        pthread_join(t, NULL);
    }
    name = 3;
    pthread_kill(pthread_self(), SIGUSR1); // with kill the kernel would choose the thread
    printf("handler of thread 1: %s\n", by_a ? "run" : "never run, it was replaced");
    printf("handler of thread 2: run by thread %d, the main one\n", (int)by_b);
    // --8<-- [end:threads]
    expect(by_a == 0 && by_b == 3, "one handler for the process");
}
