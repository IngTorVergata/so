// A child that has ended stays in the process table, as a zombie, until its parent asks for its
// exit code.
#include <signal.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// The state letter that `ps` shows for a process, 0 if the process does not exist.
static char state_of(pid_t pid) {
    char command[64], line[16] = {0};
    snprintf(command, sizeof command, "ps -o stat= -p %d", (int)pid);
    FILE *ps = popen(command, "r");
    if (ps == NULL) {
        die("ps");
    }
    if (fgets(line, sizeof line, ps) == NULL) {
        line[0] = 0;
    }
    pclose(ps);
    return line[0];
}

int main(void) {
    // --8<-- [start:zombie]
    pid_t child = fork();
    if (child == -1) {
        die("fork");
    }
    if (child == 0) {
        _exit(0); // ends at once; the parent has not called wait yet
    }
    siginfo_t info;
    waitid(P_PID, child, &info, WEXITED | WNOWAIT); // wait for the end, but leave the zombie there
    printf("after the end of the child: state %c\n", state_of(child));
    waitpid(child, NULL, 0); // now its entry in the table is released
    printf("after waitpid: %s\n", state_of(child) ? "still there" : "gone");
    // --8<-- [end:zombie]
    expect(state_of(child) == 0, "zombie collected");
}
