// Creating a process costs more than creating a thread: there is an address space to duplicate.
#include <pthread.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:cost]
enum { TIMES = 1000 };

static void *nothing(void *arg) {
    return arg;
}

static double now(void) { // microseconds
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec * 1e6 + (double)t.tv_nsec / 1e3;
}

int main(void) {
    double start = now();
    for (int i = 0; i < TIMES; i++) {
        pid_t pid = fork();
        if (pid == -1) {
            die("fork");
        }
        if (pid == 0) {
            _exit(0);
        }
        waitpid(pid, NULL, 0);
    }
    printf("process: %.0f us each\n", (now() - start) / TIMES);

    start = now();
    for (int i = 0; i < TIMES; i++) {
        pthread_t t;
        if (pthread_create(&t, NULL, nothing, NULL) != 0) {
            die("pthread_create");
        }
        pthread_join(t, NULL);
    }
    printf("thread:  %.0f us each\n", (now() - start) / TIMES);
}

// --8<-- [end:cost]
