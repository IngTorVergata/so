// How did a child end? By itself with a code, or killed by a signal: the status tells which.
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:status]
static void describe(int status) {
    if (WIFEXITED(status)) { // low byte 0, exit code in the second byte
        printf("status %#06x: exited with code %d\n", status, WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) { // number of the signal in the low 7 bits
        printf("status %#06x: killed by signal %d\n", status, WTERMSIG(status));
    }
}

int main(void) {
    int status;
    pid_t pid = fork();
    if (pid == 0) {
        _exit(3);
    }
    waitpid(pid, &status, 0);
    describe(status);
    expect(WIFEXITED(status) && WEXITSTATUS(status) == 3, "exit code");

    pid = fork();
    if (pid == 0) {
        while (1) {
            pause(); // sleeps until a signal arrives
        }
    }
    if (kill(pid, SIGKILL) == -1) { // no handler can stop this one
        die("kill");
    }
    waitpid(pid, &status, 0);
    describe(status);
    expect(WIFSIGNALED(status) && WTERMSIG(status) == SIGKILL, "signal");
}

// --8<-- [end:status]
