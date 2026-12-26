// n consecutive forks make 2^n processes: every process, parents and children, executes the
// following ones.
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    int fd[2], processes = 0;
    pid_t first = getpid();
    char c = '.';

    if (pipe(fd) == -1) {
        die("pipe");
    }
    // --8<-- [start:count]
    for (int i = 0; i < 3; i++) {
        if (fork() == -1) {
            die("fork");
        }
    }
    write(fd[1], &c, 1); // one byte for every process that gets here
    // --8<-- [end:count]
    close(fd[1]);
    while (wait(NULL) > 0) { // each process waits for its own children
    }
    if (getpid() != first) {
        return 0;
    }
    while (read(fd[0], &c, 1) == 1) { // ends when nobody has the write end open any more
        processes++;
    }
    printf("3 forks in a row: %d processes\n", processes);
    expect(processes == 8, "2^3 processes");
}
