// A spinlock from an atomic read-modify-write instruction, and the mutex that puts the waiting
// thread to sleep.
#include <pthread.h>
#include <sched.h>
#include <stdatomic.h>

#include "../common.h"

// --8<-- [start:spin]
typedef atomic_int spinlock_t; // 0 free, 1 taken

static int try_lock(spinlock_t *l) {
    int expected = 0;
    // Compare and swap: if *l is 0 it becomes 1, in one indivisible step (lock cmpxchg on x86).
    return atomic_compare_exchange_strong(l, &expected, 1);
}

static void lock(spinlock_t *l) {
    while (!try_lock(l)) {
        sched_yield(); // give way: with more threads than CPUs the owner may not be running
    }
}

static void unlock(spinlock_t *l) {
    atomic_store(l, 0);
}

// --8<-- [end:spin]

// --8<-- [start:mutex]
enum { THREADS = 4, TIMES = 50000 };

static spinlock_t spin;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static int with_spin, with_mutex; // ordinary variables: only the locks protect them

static void *work(void *arg) {
    (void)arg;
    for (int i = 0; i < TIMES; i++) {
        lock(&spin);
        with_spin++;
        unlock(&spin);

        pthread_mutex_lock(&mutex); // if it is taken, the thread goes to sleep
        with_mutex++;
        pthread_mutex_unlock(&mutex); // only the thread that locked it may do this
    }
    return NULL;
}

// --8<-- [end:mutex]

int main(void) {
    pthread_t t[THREADS];
    for (int i = 0; i < THREADS; i++) {
        if (pthread_create(&t[i], NULL, work, NULL) != 0) {
            die("pthread_create");
        }
    }
    for (int i = 0; i < THREADS; i++) {
        pthread_join(t[i], NULL);
    }
    printf("spinlock %d, mutex %d, expected %d\n", with_spin, with_mutex, THREADS * TIMES);
    expect(with_spin == THREADS * TIMES && with_mutex == THREADS * TIMES, "no lost increments");
}
