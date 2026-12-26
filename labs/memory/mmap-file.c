// A file mapped in memory: reading and writing the file become ordinary memory accesses.
#include <ctype.h>
#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    char name[] = "/tmp/so-mmap-XXXXXX", back[16] = {0};
    int fd = mkstemp(name);
    if (fd == -1) {
        die("mkstemp");
    }
    write(fd, "lower case", 10);

    // --8<-- [start:file]
    struct stat st;
    fstat(fd, &st);
    char *text = mmap(NULL, (size_t)st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (text == MAP_FAILED) {
        die("mmap");
    }
    for (off_t i = 0; i < st.st_size; i++) {
        text[i] = (char)toupper((unsigned char)text[i]); // no read, no write: it is memory
    }
    msync(text, (size_t)st.st_size,
          MS_SYNC); // force it to disk now, instead of when the kernel likes
    munmap(text, (size_t)st.st_size);
    // --8<-- [end:file]

    pread(fd, back, sizeof back - 1, 0);
    printf("in the file: %s\n", back);
    expect(strcmp(back, "LOWER CASE") == 0, "file updated");
    close(fd);
    unlink(name);
}
