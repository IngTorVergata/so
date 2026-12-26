// cp in a few lines: open, read, write, close. read and write may handle fewer bytes than asked.
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:copy]
static void write_all(int fd, const char *buffer, size_t size) {
    while (size > 0) {
        ssize_t n = write(fd, buffer, size);
        if (n == -1) {
            die("write");
        }
        buffer += n;
        size -= (size_t)n;
    }
}

static void copy(const char *from, const char *to) {
    char buffer[4096];
    ssize_t n;
    int in = open(from, O_RDONLY);
    if (in == -1) {
        die(from);
    }
    int out = open(to, O_WRONLY | O_CREAT | O_TRUNC, 0644); // the mode counts only on creation
    if (out == -1) {
        die(to);
    }
    while ((n = read(in, buffer, sizeof buffer)) > 0) { // 0 is the end of the file
        write_all(out, buffer, (size_t)n);
    }
    if (n == -1) {
        die("read");
    }
    close(in);
    if (close(out) == -1) { // a delayed write error can show up here
        die("close");
    }
}

// --8<-- [end:copy]

int main(int argc, char *argv[]) {
    if (argc == 3) {
        copy(argv[1], argv[2]);
        return 0;
    }
    char from[] = "/tmp/so-copy-XXXXXX", to[sizeof from + 4], big[10000], back[sizeof big];
    int fd = mkstemp(from);
    if (fd == -1) {
        die("mkstemp");
    }
    memset(big, 'x', sizeof big);
    write_all(fd, big, sizeof big);
    close(fd);
    snprintf(to, sizeof to, "%s.out", from);
    copy(from, to);
    fd = open(to, O_RDONLY);
    expect(read(fd, back, sizeof back) == sizeof back && !memcmp(big, back, sizeof back),
           "equal files");
    close(fd);
    unlink(from);
    unlink(to);
    puts("copy: ok (usage: copy FROM TO)");
}
