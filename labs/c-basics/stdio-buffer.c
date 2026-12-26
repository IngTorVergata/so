// printf fills a buffer in user memory; write goes straight to the kernel. So the order can change.
#include <errno.h>
#include <string.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    int fd[2];
    char seen[64] = {0};

    // Output into a pipe, so that we can look at the order in which the bytes reach the kernel.
    if (pipe(fd) == -1) {
        die("pipe");
    }
    FILE *out = fdopen(fd[1], "w");
    if (out == NULL) {
        die("fdopen");
    }
    // --8<-- [start:order]
    fprintf(out, "first ");     // stays in the buffer of the C library
    write(fd[1], "second ", 7); // system call: the kernel has it now
    fflush(out);                // the buffer goes out with a write of its own
    // --8<-- [end:order]
    fclose(out);
    if (read(fd[0], seen, sizeof seen - 1) == -1) {
        die("read");
    }
    printf("order seen by the kernel: %s\n", seen);
    expect(strcmp(seen, "second first ") == 0, "printf before write");

    // --8<-- [start:errno]
    if (write(-1, "x", 1) == -1) { // descriptor -1 is never valid
        printf("write failed: errno %d, %s\n", errno, strerror(errno));
    }
    // --8<-- [end:errno]
    expect(errno == EBADF, "wrong errno");
}
