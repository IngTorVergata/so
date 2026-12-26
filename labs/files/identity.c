// Real and effective user: only root may become somebody else.
#include <errno.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    int status;
    // --8<-- [start:identity]
    printf("real user %d, effective user %d\n", (int)getuid(), (int)geteuid());
    fflush(stdout);

    pid_t pid = fork(); // the identity is inherited, and changing it affects only the child
    if (pid == 0) {
        uid_t other = geteuid() == 0 ? 1 : 0; // root becomes user 1, the others try to become root
        if (setuid(other) == -1) {
            printf("setuid(%d): %s\n", (int)other, strerror(errno));
        } else {
            printf("setuid(%d): now user %d, no way back: %s\n", (int)other, (int)getuid(),
                   setuid(0) == -1 ? strerror(errno) : "root again");
        }
        exit(0);
    }
    waitpid(pid, &status, 0);
    printf("the parent is still user %d\n", (int)getuid());
    // --8<-- [end:identity]
    expect(WIFEXITED(status) && WEXITSTATUS(status) == 0, "child");
}
