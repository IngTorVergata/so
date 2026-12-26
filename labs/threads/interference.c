// A stack is private only by convention: another thread that knows an address can write there.
#include <pthread.h>

#include "../common.h"

// --8<-- [start:interference]
static void *intruder(void *address) {
    *(int *)address = 99; // a variable in the stack of another thread
    return NULL;
}

static void *victim(void *arg) {
    volatile int local = 1; // volatile: read it again from memory every time
    pthread_t t;
    (void)arg;
    printf("before: %d\n", local);
    if (pthread_create(&t, NULL, intruder, (void *)&local) != 0) {
        die("pthread_create");
    }
    pthread_join(t, NULL);
    printf("after:  %d\n", local); // this function never changed it
    return local == 99 ? arg : NULL;
}

// --8<-- [end:interference]

int main(void) {
    pthread_t t;
    void *result;
    int token;
    if (pthread_create(&t, NULL, victim, &token) != 0) {
        die("pthread_create");
    }
    pthread_join(t, &result);
    expect(result == &token, "local variable overwritten");
}
