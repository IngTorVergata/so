// A named pipe: two processes meet at a path of the file system, and need not be related.
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    char name[64], buffer[32] = {0};
    snprintf(name, sizeof name, "/tmp/so-fifo-%d", (int)getpid());
    // --8<-- [start:fifo]
    if (mkfifo(name, 0600) == -1) {
        die("mkfifo");
    }
    pid_t pid = fork(); // it could just as well be another program that knows the name
    if (pid == 0) {
        int out = open(name, O_WRONLY); // blocks until somebody opens it to read
        write(out, "through a FIFO", 14);
        _exit(0);
    }
    int in = open(name, O_RDONLY); // blocks until somebody opens it to write
    if (in == -1) {
        die(name);
    }
    read(in, buffer, sizeof buffer - 1);
    printf("received: %s\n", buffer);
    unlink(name); // the name stays in the directory until it is removed
    // --8<-- [end:fifo]
    waitpid(pid, NULL, 0);
    expect(strcmp(buffer, "through a FIFO") == 0, "message");
}
