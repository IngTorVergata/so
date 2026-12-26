// The core of a shell: read a line, split it into words, fork, exec, wait.
#include <errno.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:shell]
enum { MAX_WORDS = 32 };

// Runs one command line and returns its exit code, or -1 for an empty line.
static int run(char *line) {
    char *argv[MAX_WORDS + 1];
    int n = 0, status;

    for (char *w = strtok(line, " \t\n"); w != NULL && n < MAX_WORDS; w = strtok(NULL, " \t\n")) {
        argv[n++] = w;
    }
    argv[n] = NULL; // exec wants the array to end with NULL
    if (n == 0) {
        return -1;
    }
    if (strcmp(argv[0], "cd") ==
        0) { // internal command: a child would change only its own directory
        return n > 1 && chdir(argv[1]) == 0 ? 0 : 1;
    }
    pid_t pid = fork();
    if (pid == -1) {
        die("fork");
    }
    if (pid == 0) {
        execvp(argv[0], argv); // looks for the program in the directories of PATH
        fprintf(stderr, "%s: %s\n", argv[0], strerror(errno));
        _exit(127); // only reached if exec failed: on success this code no longer exists
    }
    if (waitpid(pid, &status, 0) == -1) {
        die("waitpid");
    }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
}

int main(int argc, char *argv[]) {
    char line[256];
    if (argc > 1 && strcmp(argv[1], "-i") == 0) { // interactive
        while (printf("$ "), fflush(stdout), fgets(line, sizeof line, stdin) != NULL) {
            run(line);
        }
        return 0;
    }
    // --8<-- [end:shell]
    char echo[] = "echo hello from a child", no[] = "false", none[] = "no-such-command",
         cd[] = "cd /";
    expect(run(echo) == 0, "echo");
    expect(run(no) == 1, "exit code of false");
    expect(run(none) == 127, "exec failure");
    expect(run(cd) == 0 && getcwd(line, sizeof line) && strcmp(line, "/") == 0, "cd");
    puts("shell: ok (try it with -i)");
}
