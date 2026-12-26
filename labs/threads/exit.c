// The first thread may end before the others: the process lives as long as one thread is left.
#include <pthread.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:exit]
static void *survivor(void *main_thread) {
    pthread_join(*(pthread_t *)main_thread, NULL); // main is a thread like the others
    printf("main has ended, I am still here\n");
    exit(0); // this one ends the whole process
}

int main(void) {
    static pthread_t me; // static: it must outlive main's stack
    pthread_t t;
    me = pthread_self();
    if (pthread_create(&t, NULL, survivor, &me) != 0) {
        die("pthread_create");
    }
    printf("main ends with pthread_exit\n");
    pthread_exit(NULL); // a return here would be an exit, and end the other thread too
}

// --8<-- [end:exit]
