// The POSIX semaphores: named, found through a name, and unnamed, in memory that the processes
// share.
#include <fcntl.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:turns]
enum { ITEMS = 1000 };

// One slot only: `empty` starts at 1, `full` at 0, and producer and consumer take turns.
static int exchange(sem_t *empty, sem_t *full, int *slot) {
    int good = 0;
    pid_t pid = fork();
    if (pid == -1) {
        die("fork");
    }
    if (pid == 0) {
        for (int i = 0; i < ITEMS; i++) {
            sem_wait(empty); // the wait of the theory
            *slot = i;
            sem_post(full); // the signal
        }
        _exit(0);
    }
    for (int i = 0; i < ITEMS; i++) {
        sem_wait(full);
        good += *slot == i;
        sem_post(empty);
    }
    waitpid(pid, NULL, 0);
    return good;
}

// --8<-- [end:turns]

int main(void) {
    // --8<-- [start:named]
    char empty_name[32], full_name[32];
    snprintf(empty_name, sizeof empty_name, "/so-empty-%d", (int)getpid());
    snprintf(full_name, sizeof full_name, "/so-full-%d", (int)getpid());
    // Any process that knows the name can open the same semaphore.
    sem_t *empty = sem_open(empty_name, O_CREAT | O_EXCL, 0600, 1);
    sem_t *full = sem_open(full_name, O_CREAT | O_EXCL, 0600, 0);
    int *slot = mmap(NULL, sizeof *slot, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (empty == SEM_FAILED || full == SEM_FAILED || slot == MAP_FAILED) { // SEM_FAILED, not NULL
        die("sem_open");
    }
    sem_unlink(empty_name); // the name goes away now, the semaphores when nobody has them open
    sem_unlink(full_name);
    int good = exchange(empty, full, slot);
    printf("named:   %d items\n", good);
    // --8<-- [end:named]
    expect(good == ITEMS, "named semaphores");

#ifdef __linux__ // macOS declares sem_init but does not implement it
    // --8<-- [start:unnamed]
    sem_t *pair =
        mmap(NULL, 2 * sizeof *pair, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (pair == MAP_FAILED || sem_init(&pair[0], 1, 1) == -1 || // 1: shared between processes
        sem_init(&pair[1], 1, 0) == -1) {
        die("sem_init");
    }
    good = exchange(&pair[0], &pair[1], slot);
    printf("unnamed: %d items\n", good);
    // --8<-- [end:unnamed]
    expect(good == ITEMS, "unnamed semaphores");
#endif
}
