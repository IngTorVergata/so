// What the shell does for `sort < file`: descriptor 0 becomes the file, then exec.
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    char name[] = "/tmp/so-redirect-XXXXXX", out[64] = {0};
    int fd = mkstemp(name), result[2];
    if (fd == -1 || pipe(result) == -1) {
        die("setup");
    }
    write(fd, "pear\napple\n", 11);
    close(fd);
    fflush(stdout);
    pid_t pid = fork();
    if (pid == 0) {
        // --8<-- [start:redirect]
        int in = open(name, O_RDONLY);
        if (in == -1) {
            die(name);
        }
        dup2(in, STDIN_FILENO); // descriptor 0 now refers to the file
        close(in);              // the original is not needed any more
        dup2(result[1], STDOUT_FILENO);
        close(result[0]);
        close(result[1]);
        execlp("sort", "sort", (char *)NULL); // descriptors survive exec
        die("sort");
        // --8<-- [end:redirect]
    }
    close(result[1]);
    for (ssize_t n, used = 0; (n = read(result[0], out + used, sizeof out - 1 - used)) > 0;) {
        used += n;
    }
    waitpid(pid, NULL, 0);
    unlink(name);
    printf("sorted:\n%s", out);
    expect(strcmp(out, "apple\npear\n") == 0, "sorted output");
}
