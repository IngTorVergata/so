// Producer and consumer with mutexes and with spinlocks: one lock for the buffer, or two for every
// slot.
#include <pthread.h>
#include <sched.h>
#include <stdatomic.h>

#include "../common.h"

enum { SLOTS = 8, ITEMS = 100000 };

typedef atomic_int spinlock_t; // 0 free, 1 taken

static void lock(spinlock_t *l) {
    int expected = 0;
    while (!atomic_compare_exchange_weak(l, &expected, 1)) {
        expected = 0; // the failed attempt wrote the current value here
        sched_yield();
    }
}

static void unlock(spinlock_t *l) {
    atomic_store(l, 0);
}

static int slot[SLOTS];

// --8<-- [start:global]
static pthread_mutex_t whole = PTHREAD_MUTEX_INITIALIZER;
static int items; // how many slots are full

static void put_global(int i) {
    for (int done = 0; !done;) {
        pthread_mutex_lock(&whole);
        if (items < SLOTS) { // the condition can only be checked with the lock
            slot[i % SLOTS] = i;
            items++;
            done = 1;
        }
        pthread_mutex_unlock(&whole); // full: let the consumer in, then try again
        if (!done) {
            sched_yield();
        }
    }
}

static int get_global(int i) {
    int value = -1;
    while (value == -1) {
        pthread_mutex_lock(&whole);
        if (items > 0) {
            value = slot[i % SLOTS];
            items--;
        }
        pthread_mutex_unlock(&whole);
        if (value == -1) {
            sched_yield();
        }
    }
    return value;
}

// --8<-- [end:global]

// --8<-- [start:slots]
// empty[i] is free when slot i can be written, full[i] when it can be read. The thread that takes a
// lock is not the one that releases it: a spinlock allows it, a mutex does not.
static spinlock_t empty[SLOTS], full[SLOTS];

static void put_slot(int i) {
    lock(&empty[i % SLOTS]);
    slot[i % SLOTS] = i;
    unlock(&full[i % SLOTS]);
}

static int get_slot(int i) {
    lock(&full[i % SLOTS]);
    int value = slot[i % SLOTS];
    unlock(&empty[i % SLOTS]);
    return value;
}

// --8<-- [end:slots]

typedef void (*put_t)(int);

static void *produce(void *arg) {
    put_t put = *(put_t *)arg;
    for (int i = 0; i < ITEMS; i++) {
        put(i);
    }
    return NULL;
}

static int in_order(put_t put, int (*get)(int)) {
    pthread_t t;
    int good = 0;
    if (pthread_create(&t, NULL, produce, &put) != 0) {
        die("pthread_create");
    }
    for (int i = 0; i < ITEMS; i++) {
        good += get(i) == i;
    }
    pthread_join(t, NULL);
    return good;
}

int main(void) {
    int global = in_order(put_global, get_global);
    for (int i = 0; i < SLOTS; i++) {
        lock(&full[i]); // at the start nothing can be read
    }
    int slots = in_order(put_slot, get_slot);
    printf("one mutex:          %d items in order\n", global);
    printf("two spins per slot: %d items in order\n", slots);
    expect(global == ITEMS && slots == ITEMS, "every item once, in order");
}
