// The same number of forks, two different trees: a chain and a fan.
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

enum { FORKS = 3 };

static int wait_child(void) {
    int status;
    if (wait(&status) == -1) {
        die("wait");
    }
    return WEXITSTATUS(status);
}

int main(void) {
    // --8<-- [start:chain]
    int depth = 0; // chain: only the newest process forks again
    pid_t first = getpid();
    while (depth < FORKS && fork() == 0) {
        depth++;
    }
    int deepest = depth < FORKS ? wait_child() : depth;
    if (getpid() != first) {
        _exit(deepest); // each process passes the answer on to its parent
    }
    printf("chain: the last process is at depth %d\n", deepest);
    // --8<-- [end:chain]
    fflush(stdout);
    // --8<-- [start:fan]
    int children = 0; // fan: only the first process forks
    for (int i = 0; i < FORKS; i++) {
        if (fork() == 0) {
            _exit(1); // without this, the children would fork too: 2^3 processes
        }
    }
    for (int i = 0; i < FORKS; i++) {
        children += wait_child();
    }
    printf("fan:   one parent with %d children\n", children);
    // --8<-- [end:fan]
    expect(deepest == FORKS && children == FORKS, "shapes");
}
