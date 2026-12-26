// A child whose parent ends first is adopted by another process, which will collect its exit code.
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    int fd[2];
    char go;

    if (pipe(fd) == -1) {
        die("pipe");
    }
    // --8<-- [start:orphan]
    pid_t parent = fork();
    if (parent == 0) { // this process has a child, then ends without waiting for it
        pid_t me = getpid();
        if (fork() == 0) {
            printf("child:  my parent is %d\n", (int)getppid());
            fflush(stdout);
            write(fd[1], "x", 1); // now the parent may end
            while (getppid() == me) {
                usleep(1000);
            }
            printf("orphan: my parent is %d\n", (int)getppid());
            exit(0);
        }
        read(fd[0], &go, 1);
        _exit(0);
    }
    waitpid(parent, NULL, 0); // the grandchild is not ours: we cannot wait for it
    // --8<-- [end:orphan]
    close(fd[1]);
    while (read(fd[0], &go, 1) > 0) { // returns 0 when the orphan has ended too
    }
    expect(waitpid(-1, NULL, WNOHANG) == -1, "the orphan is not our child");
}
