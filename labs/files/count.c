// Counts characters, words and lines like `wc`, then reads the same open file again from the start.
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:count]
typedef struct {
    int chars, words, lines;
} count_t;

static count_t count(int fd) {
    char buffer[4]; // small on purpose: a word may be split between two reads
    count_t c = {0};
    int inside = 0; // are we in the middle of a word? It must survive the end of the buffer
    ssize_t n;
    lseek(fd, 0, SEEK_SET); // the file pointer is at the end after the previous count
    while ((n = read(fd, buffer, sizeof buffer)) > 0) {
        for (ssize_t i = 0; i < n; i++) {
            int blank = buffer[i] == ' ' || buffer[i] == '\n';
            c.words += !blank && !inside;
            inside = !blank;
            c.lines += buffer[i] == '\n';
        }
        c.chars += (int)n;
    }
    return c;
}

int main(void) {
    char name[] = "/tmp/so-count-XXXXXX";
    int fd = mkstemp(name), writer = open(name, O_WRONLY | O_APPEND);
    if (fd == -1 || writer == -1) {
        die(name);
    }
    write(writer, "one process writes\n", 19);
    count_t c = count(fd);
    printf("%d characters, %d words, %d lines\n", c.chars, c.words, c.lines);

    write(writer, "another reads\n", 14); // another descriptor, the same file
    c = count(fd);
    printf("%d characters, %d words, %d lines\n", c.chars, c.words, c.lines);
    // --8<-- [end:count]
    close(fd);
    close(writer);
    unlink(name);
    expect(c.chars == 33 && c.words == 5 && c.lines == 2, "counts");
}
