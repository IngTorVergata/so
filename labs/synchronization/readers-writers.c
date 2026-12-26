// Readers and writers with POSIX named semaphores: many readers together, a writer alone.
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:rw]
static sem_t *guard; // protects the counter `readers`
static sem_t *room;  // who holds it owns the data: one writer, or all the readers as a group
static int readers;

static void start_read(void) {
    sem_wait(guard);
    if (++readers == 1) {
        sem_wait(room); // the first reader takes the data for everyone
    }
    sem_post(guard);
}

static void end_read(void) {
    sem_wait(guard);
    if (--readers == 0) {
        sem_post(room); // the last one gives it back
    }
    sem_post(guard);
}

// --8<-- [end:rw]

enum { TIMES = 2000 };

static int a, b; // the writer keeps them equal: a reader must never see them different
static int torn;

static void *reader(void *arg) {
    for (int i = 0; i < TIMES; i++) {
        start_read();
        *(int *)arg |= a != b;
        end_read();
    }
    return NULL;
}

static void *writer(void *arg) {
    (void)arg;
    for (int i = 0; i < TIMES; i++) {
        sem_wait(room);
        a++;
        b++;
        sem_post(room);
    }
    return NULL;
}

// --8<-- [start:open]
static sem_t *create(const char *name, unsigned value) {
    sem_t *s = sem_open(name, O_CREAT | O_EXCL, 0600, value);
    if (s == SEM_FAILED) {
        die("sem_open");
    }
    sem_unlink(name); // threads share the pointer, so the name is not needed any more
    return s;
}

// --8<-- [end:open]

int main(void) {
    char name[32];
    int torn1 = 0, torn2 = 0;
    pthread_t r1, r2, w;
    snprintf(name, sizeof name, "/so-%d", (int)getpid());
    guard = create(name, 1);
    room = create(name, 1);
    if (pthread_create(&r1, NULL, reader, &torn1) || pthread_create(&r2, NULL, reader, &torn2) ||
        pthread_create(&w, NULL, writer, NULL)) {
        die("pthread_create");
    }
    pthread_join(r1, NULL);
    pthread_join(r2, NULL);
    pthread_join(w, NULL);
    torn = torn1 || torn2;
    printf("%d writes, inconsistent reads: %s\n", a, torn ? "yes" : "none");
    expect(a == TIMES && b == TIMES && !torn, "consistent reads");
}
