// fork duplicates the caller; wait collects the exit code of a child.
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    // --8<-- [start:fork]
    int x = 1, status;
    pid_t pid = fork();

    if (pid == -1) {
        die("fork");
    }
    if (pid == 0) { // child: its x is a copy
        x += 41;
        printf("child:  x = %d\n", x);
        exit(7); // also empties the stdio buffers
    }
    if (waitpid(pid, &status, 0) == -1) { // parent: blocked until the child ends
        die("waitpid");
    }
    if (WIFEXITED(status)) { // the exit code is in the second byte of status
        printf("parent: x = %d, child exited with %d\n", x, WEXITSTATUS(status));
    }
    // --8<-- [end:fork]
    expect(x == 1 && WIFEXITED(status) && ((status >> 8) & 255) == 7, "copy of x, exit code");
}
