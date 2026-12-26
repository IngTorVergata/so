// A shell that understands `a | b | c`: one pipe between each command and the next.
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:shell]
enum { MAX_WORDS = 16 };

static void exec_words(char *command) {
    char *argv[MAX_WORDS + 1], *place;
    int n = 0;
    for (char *w = strtok_r(command, " \n", &place); w != NULL && n < MAX_WORDS;
         w = strtok_r(NULL, " \n", &place)) {
        argv[n++] = w;
    }
    argv[n] = NULL;
    if (n > 0) {
        execvp(argv[0], argv);
        perror(argv[0]);
    }
    _exit(127);
}

static void run(char *line) {
    int input = STDIN_FILENO; // what the next command will read
    char *command, *rest = line;
    fflush(stdout);
    while ((command = strsep(&rest, "|")) != NULL) {
        int fd[2] = {-1, STDOUT_FILENO}; // the last command writes to the terminal
        if (rest != NULL && pipe(fd) == -1) {
            die("pipe");
        }
        if (fork() == 0) {
            if (input != STDIN_FILENO) {
                dup2(input, STDIN_FILENO);
                close(input);
            }
            if (fd[1] != STDOUT_FILENO) {
                dup2(fd[1], STDOUT_FILENO);
                close(fd[1]);
                close(fd[0]);
            }
            exec_words(command);
        }
        if (input != STDIN_FILENO) { // the parent keeps no end open
            close(input);
        }
        if (fd[1] != STDOUT_FILENO) {
            close(fd[1]);
        }
        input = fd[0];
    }
    while (wait(NULL) > 0) { // the commands run together: wait for all of them
    }
}

// --8<-- [end:shell]

int main(int argc, char *argv[]) {
    char line[256];
    if (argc > 1 && strcmp(argv[1], "-i") == 0) { // interactive
        while (printf("$ "), fflush(stdout), fgets(line, sizeof line, stdin) != NULL) {
            run(line);
        }
        return 0;
    }
    char one[] = "echo one", three[] = "printf b\\na\\nb\\n | sort | uniq";
    run(one);
    run(three);
}
