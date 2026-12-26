// Threads share the address space; each has its own stack and its own thread-local variables.
#include <pthread.h>

#include "../common.h"

// --8<-- [start:threads]
enum { THREADS = 4, N = 1000 };

typedef struct {
    int from, to; // input
    long sum;     // output
} job_t;

static int v[N];
static __thread int calls; // thread-local storage: one instance for every thread

static void *add(void *arg) {
    job_t *job = arg;
    for (int i = job->from; i < job->to; i++) {
        job->sum += v[i];
        calls++;
    }
    return job; // the same as pthread_exit(job)
}

int main(void) {
    pthread_t tid[THREADS];
    job_t job[THREADS]; // each thread writes only in its own element: no synchronisation needed
    long total = 0;

    for (int i = 0; i < N; i++) {
        v[i] = i + 1;
    }
    for (int i = 0; i < THREADS; i++) {
        job[i] = (job_t){.from = i * N / THREADS, .to = (i + 1) * N / THREADS};
        if (pthread_create(&tid[i], NULL, add, &job[i]) != 0) {
            die("pthread_create");
        }
    }
    for (int i = 0; i < THREADS; i++) {
        void *result;
        pthread_join(tid[i], &result); // like waitpid, for a thread
        total += ((job_t *)result)->sum;
    }
    printf("1 + 2 + ... + %d = %ld, calls in the main thread = %d\n", N, total, calls);
    // --8<-- [end:threads]
    expect(total == 500500 && calls == 0, "sum and thread-local variable");
}
