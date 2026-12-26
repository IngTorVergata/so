// System V shared memory: created with a key, attached by whoever knows it, removed explicitly.
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    // --8<-- [start:shm]
    int id =
        shmget(IPC_PRIVATE, 4096, IPC_CREAT | 0600); // a key instead, between unrelated processes
    if (id == -1) {
        die("shmget");
    }
    pid_t pid = fork();
    if (pid == 0) {
        char *p = shmat(id, NULL, 0); // the kernel chooses the address
        if (p == (void *)-1) {
            die("shmat");
        }
        strcpy(p, "left by the child");
        shmdt(p);
        _exit(0);
    }
    waitpid(pid, NULL, 0);
    char *p = shmat(id, NULL, SHM_RDONLY);
    if (p == (void *)-1) {
        die("shmat");
    }
    printf("found: %s\n", p);
    expect(strcmp(p, "left by the child") == 0, "content");
    shmdt(p);
    shmctl(id, IPC_RMID, NULL); // otherwise it stays until the next reboot: see `ipcs -m`
    // --8<-- [end:shm]
}
