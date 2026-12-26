// A thread that computes uses the CPU all the time, one that sleeps does not use it at all.
#ifdef __linux__
#define _GNU_SOURCE
#include <sched.h>
#endif
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:busy]
static double ms(clockid_t clock) {
    struct timespec t;
    clock_gettime(clock, &t);
    return (double)t.tv_sec * 1e3 + (double)t.tv_nsec / 1e6;
}

static void *loop(void *arg) { // busy for 200 ms on the clock on the wall
    double end = ms(CLOCK_MONOTONIC) + 200;
    while (ms(CLOCK_MONOTONIC) < end) {
    }
    return arg;
}

// CPU time used by the whole process while `threads` threads are busy.
static double busy(int threads) {
    pthread_t t[8];
    double start = ms(CLOCK_PROCESS_CPUTIME_ID);
    for (int i = 0; i < threads; i++) {
        if (pthread_create(&t[i], NULL, loop, NULL) != 0) {
            die("pthread_create");
        }
    }
    for (int i = 0; i < threads; i++) {
        pthread_join(t[i], NULL);
    }
    return ms(CLOCK_PROCESS_CPUTIME_ID) - start;
}

// --8<-- [end:busy]

int main(void) {
    double start = ms(CLOCK_PROCESS_CPUTIME_ID);
    usleep(200000);
    double asleep = ms(CLOCK_PROCESS_CPUTIME_ID) - start;
    printf("asleep for 200 ms:      %.0f ms of CPU\n", asleep);
    printf("1 busy thread, 200 ms:  %.0f ms of CPU\n", busy(1));
    printf("4 busy threads, 200 ms: %.0f ms of CPU\n", busy(4));
#ifdef __linux__
    cpu_set_t one;
    CPU_ZERO(&one);
    CPU_SET(sched_getcpu(), &one);
    if (sched_setaffinity(0, sizeof one, &one) == -1) {
        die("sched_setaffinity");
    }
    printf("the same on one CPU:    %.0f ms of CPU\n", busy(4));
#endif
    expect(asleep < 50, "sleeping costs nothing");
}
