// Producer and consumer in two processes: System V semaphores and shared memory.
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:sem]
#ifdef __linux__
union semun { // Linux wants the program to define it
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};
#endif

enum { FREE, FULL, SEMAPHORES }; // free slots, slots with an item: elements of one semaphore set

// Adds `delta` to a semaphore; a decrement that would go below zero blocks.
static void change(int set, int which, int delta) {
    struct sembuf op = {.sem_num = (unsigned short)which, .sem_op = (short)delta};
    if (semop(set, &op, 1) == -1) {
        die("semop");
    }
}

// --8<-- [end:sem]

int main(void) {
    enum { SLOTS = 4, ITEMS = 1000 };

    int set = semget(IPC_PRIVATE, SEMAPHORES, IPC_CREAT | 0600);
    int shm = shmget(IPC_PRIVATE, SLOTS * sizeof(int), IPC_CREAT | 0600);
    int *slot = shm == -1 ? (void *)-1 : shmat(shm, NULL, 0);
    if (set == -1 || slot == (void *)-1) {
        die("setup");
    }
    // --8<-- [start:prodcons]
    semctl(set, FREE, SETVAL, (union semun){.val = SLOTS}); // at the start every slot is free
    semctl(set, FULL, SETVAL, (union semun){.val = 0});

    pid_t pid = fork(); // the attached shared memory is inherited
    if (pid == -1) {
        die("fork");
    }
    if (pid == 0) { // producer
        for (int i = 0; i < ITEMS; i++) {
            change(set, FREE, -1); // wait for a free slot
            slot[i % SLOTS] = i;
            change(set, FULL, +1); // announce a new item
        }
        _exit(0);
    }
    long sum = 0;
    int in_order = 1;
    for (int i = 0; i < ITEMS; i++) { // consumer
        change(set, FULL, -1);
        in_order &= slot[i % SLOTS] == i;
        sum += slot[i % SLOTS];
        change(set, FREE, +1);
    }
    // --8<-- [end:prodcons]
    waitpid(pid, NULL, 0);
    shmdt(slot);
    shmctl(shm, IPC_RMID, NULL);
    semctl(set, 0, IPC_RMID);
    printf("%d items through %d slots, in order: %s, sum %ld\n", ITEMS, SLOTS,
           in_order ? "yes" : "no", sum);
    expect(in_order && sum == 499500, "nothing lost, nothing twice");
}
