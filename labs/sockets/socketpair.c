// A pair of connected AF_UNIX sockets: like a pipe, but in both directions.
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    // --8<-- [start:pair]
    int s[2], x = 20;
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, s) == -1) {
        die("socketpair");
    }
    pid_t pid = fork();
    if (pid == 0) { // child: one end, to read and to write
        close(s[0]);
        read(s[1], &x, sizeof x);
        x = 2 * x + 2;
        write(s[1], &x, sizeof x);
        _exit(0);
    }
    close(s[1]);
    write(s[0], &x, sizeof x); // same machine: no conversion of the byte order
    read(s[0], &x, sizeof x);
    printf("question 20, answer %d\n", x);
    // --8<-- [end:pair]
    waitpid(pid, NULL, 0);
    expect(x == 42, "answer");
}
