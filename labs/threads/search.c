// Several threads search the same text; each counts in its own thread-local variable.
#include <pthread.h>
#include <string.h>

#include "../common.h"

// --8<-- [start:search]
static const char *const text[] = {"to",   "be", "or", "not", "to", "be",
                                   "that", "is", "to", "say", "be", "to"};

enum { WORDS = sizeof text / sizeof text[0], THREADS = 3 };

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static int next;           // shared: the first word nobody has taken yet
static __thread int found; // one for every thread

static void *search(void *wanted) {
    for (;;) {
        pthread_mutex_lock(&mutex);
        int i = next < WORDS ? next++ : -1; // like reading the next line of a file
        pthread_mutex_unlock(&mutex);
        if (i == -1) {
            return (void *)(long)found;
        }
        found += strcmp(text[i], wanted) == 0;
    }
}

int main(void) {
    pthread_t t[THREADS];
    long total = 0;
    for (int i = 0; i < THREADS; i++) {
        if (pthread_create(&t[i], NULL, search, "to") != 0) {
            die("pthread_create");
        }
    }
    for (int i = 0; i < THREADS; i++) {
        void *part;
        pthread_join(t[i], &part);
        total += (long)part;
    }
    printf("found %ld times by %d threads, by main: %d\n", total, THREADS, found);
    // --8<-- [end:search]
    expect(total == 4 && found == 0, "occurrences");
}
