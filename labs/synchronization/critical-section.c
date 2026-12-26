// A producer and a consumer that share a counter without protecting it, then with a mutex.
#include <pthread.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:section]
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static int items, protected;

static void change(int delta) {
    if (protected) {
        pthread_mutex_lock(&mutex);
    }
    int seen = items;     // read
    usleep(1000);         // here the other thread gets the CPU: usually rare, now certain
    items = seen + delta; // write: whatever happened in between is lost
    if (protected) {
        pthread_mutex_unlock(&mutex);
    }
}

static void *produce(void *arg) {
    for (int i = 0; i < 50; i++) {
        change(+1);
    }
    return arg;
}

static void *consume(void *arg) {
    for (int i = 0; i < 50; i++) {
        change(-1);
    }
    return arg;
}

static int run(void) { // 50 items in, 50 out: 0 must be left
    pthread_t p, c;
    items = 0;
    if (pthread_create(&p, NULL, produce, NULL) || pthread_create(&c, NULL, consume, NULL)) {
        die("pthread_create");
    }
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    return items;
}

// --8<-- [end:section]

int main(void) {
    int without = run();
    protected = 1;
    int with = run();
    printf("without a lock: %s\n", without == 0 ? "0, by luck" : "wrong number of items");
    printf("with a mutex:   %d items\n", with);
    expect(with == 0, "protected counter");
}
