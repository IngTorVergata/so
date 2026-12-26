// A pipe between parent and child: who does not close the ends it does not use never sees the end
// of the stream.
#include <errno.h>
#include <signal.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    // --8<-- [start:pipe]
    int fd[2]; // fd[0] to read, fd[1] to write
    if (pipe(fd) == -1) {
        die("pipe");
    }
    pid_t pid = fork(); // both processes now have both ends
    if (pid == -1) {
        die("fork");
    }
    if (pid == 0) { // child: the reader
        char buffer[8];
        ssize_t n;
        int total = 0;
        close(fd[1]); // without this, the child itself would be a writer and read would never
                      // return 0
        while ((n = read(fd[0], buffer, sizeof buffer)) > 0) {
            total += (int)n;
        }
        _exit(total);
    }
    close(fd[0]);
    write(fd[1], "a message of 22 bytes.", 22);
    close(fd[1]); // the last writer leaves: the child reads 0
    int status;
    waitpid(pid, &status, 0);
    printf("the child read %d bytes\n", WEXITSTATUS(status));
    // --8<-- [end:pipe]
    expect(WEXITSTATUS(status) == 22, "all the bytes, then the end");

    // --8<-- [start:sigpipe]
    if (pipe(fd) == -1) {
        die("pipe");
    }
    signal(SIGPIPE, SIG_IGN); // otherwise the next write would kill the process
    close(fd[0]);             // no readers left
    if (write(fd[1], "x", 1) == -1) {
        printf("write without readers: %s\n", strerror(errno));
    }
    // --8<-- [end:sigpipe]
    expect(errno == EPIPE, "broken pipe");
}
