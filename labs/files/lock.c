// A lock on a file: two processes that respect it never write at the same time.
#include <errno.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:lock]
// F_SETLK gives up at once if the file is locked, F_SETLKW waits.
static int set_lock(int fd, int command, short type) {
    struct flock l = {.l_type = type, .l_whence = SEEK_SET}; // from 0, length 0: the whole file
    return fcntl(fd, command, &l);
}

int main(void) {
    char name[] = "/tmp/so-lock-XXXXXX", c;
    int fd = mkstemp(name), ready[2];
    if (fd == -1 || pipe(ready) == -1 || set_lock(fd, F_SETLK, F_WRLCK) == -1) {
        die("setup");
    }
    pid_t pid = fork();
    if (pid == 0) { // the descriptor is inherited, the lock is not
        if (set_lock(fd, F_SETLK, F_WRLCK) == -1 && (errno == EAGAIN || errno == EACCES)) {
            printf("child:  busy\n");
            fflush(stdout);
        }
        write(ready[1], "x", 1);
        set_lock(fd, F_SETLKW, F_WRLCK); // blocks until the parent unlocks
        printf("child:  mine\n");
        exit(0);
    }
    read(ready[0], &c, 1); // the child has already tried once
    printf("parent: unlocking\n");
    fflush(stdout);
    set_lock(fd, F_SETLK, F_UNLCK);
    // --8<-- [end:lock]
    int status;
    waitpid(pid, &status, 0);
    unlink(name);
    expect(WIFEXITED(status) && WEXITSTATUS(status) == 0, "child");
}
