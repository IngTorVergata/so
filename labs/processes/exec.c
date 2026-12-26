// exec with arguments and environment chosen by the caller.
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

extern char **environ; // the environment of this process: NAME=value strings, then NULL

int main(void) {
    int variables = 0, status;
    // --8<-- [start:exec]
    for (char **v = environ; *v != NULL; v++) {
        variables++;
    }
    printf("inherited: %s\n", variables > 0 ? "some variables" : "nothing");
    fflush(stdout);

    pid_t pid = fork();
    if (pid == 0) {
        char *argv[] = {"env", NULL};
        char *envp[] = {"COURSE=so", "YEAR=2", NULL}; // nothing else will be inherited
        execve("/usr/bin/env", argv, envp);
        perror("execve"); // here only if execve failed
        _exit(127);
    }
    waitpid(pid, &status, 0);
    // --8<-- [end:exec]
    expect(WIFEXITED(status) && WEXITSTATUS(status) == 0, "env");
}
