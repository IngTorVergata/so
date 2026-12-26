// The file pointer belongs to the I/O session (the entry of the intermediate table), not to the
// descriptor.
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    char name[] = "/tmp/so-offsets-XXXXXX", c = 0, d = 0;
    // --8<-- [start:offsets]
    int fd = mkstemp(name); // creates and opens, read and write
    if (fd == -1) {
        die("mkstemp");
    }
    write(fd, "abcdef", 6);
    lseek(fd, 0, SEEK_SET); // back to the start

    pid_t pid = fork(); // the child inherits the descriptor, and with it the same session
    if (pid == 0) {
        read(fd, &c, 1);
        _exit(0);
    }
    waitpid(pid, NULL, 0);
    read(fd, &c, 1); // the child already took the 'a'

    int other = open(name, O_RDONLY); // a new open is a new session, with its own pointer
    read(other, &d, 1);
    printf("after the child: '%c', from a new open: '%c'\n", c, d);
    // --8<-- [end:offsets]
    expect(c == 'b' && d == 'a', "shared and separate pointers");

    // --8<-- [start:hole]
    struct stat st;
    lseek(fd, 1 << 20, SEEK_SET); // 1 MiB: past the end, and it is not an error
    write(fd, "z", 1);
    fstat(fd, &st);
    printf("size %lld bytes, on disk %lld\n", (long long)st.st_size, (long long)st.st_blocks * 512);
    // --8<-- [end:hole]
    expect(st.st_size == (1 << 20) + 1, "size with a hole");
    close(other);
    close(fd);
    unlink(name);
}
