// What the shell does for `ls / | wc -l`: two children joined by a pipe.
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:pipeline]
// Starts argv with `from` as standard input and `to` as standard output; closes `unused` in the
// child.
static pid_t start(char *const argv[], int from, int to, int unused) {
    pid_t pid = fork();
    if (pid == -1) {
        die("fork");
    }
    if (pid == 0) {
        if (unused != -1) {
            close(unused);
        }
        if (from != STDIN_FILENO) {
            dup2(from, STDIN_FILENO);
            close(from);
        }
        if (to != STDOUT_FILENO) {
            dup2(to, STDOUT_FILENO);
            close(to);
        }
        execvp(argv[0], argv);
        die(argv[0]);
    }
    return pid;
}

int main(void) {
    int fd[2], status;
    if (pipe(fd) == -1) {
        die("pipe");
    }
    pid_t left = start((char *[]){"ls", "/", NULL}, STDIN_FILENO, fd[1], fd[0]);
    pid_t right = start((char *[]){"wc", "-l", NULL}, fd[0], STDOUT_FILENO, fd[1]);
    close(fd[0]); // the parent too: otherwise wc would wait for ever for one more writer
    close(fd[1]);
    waitpid(left, NULL, 0);
    waitpid(right, &status, 0);
    // --8<-- [end:pipeline]
    expect(WIFEXITED(status) && WEXITSTATUS(status) == 0, "pipeline");
}
