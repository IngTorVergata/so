// A small archive: a header with the position of every file, then the files one after another.
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:format]
enum { MAX_FILES = 4 };

typedef struct {
    char name[24];
    off_t start, size;
} member_t;

typedef struct {
    char magic[8]; // recognises our archives, whatever the name of the file
    int files;
    member_t member[MAX_FILES];
} header_t;

// --8<-- [end:format]

// --8<-- [start:create]
static void create(const char *archive, const char *const names[], int n) {
    header_t h = {.magic = "so-tar", .files = n};
    char buffer[512];
    ssize_t got;
    int out = open(archive, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (out == -1) {
        die(archive);
    }
    lseek(out, sizeof h, SEEK_SET); // leave room: positions and sizes are not known yet
    for (int i = 0; i < n; i++) {
        int in = open(names[i], O_RDONLY);
        if (in == -1) {
            die(names[i]);
        }
        snprintf(h.member[i].name, sizeof h.member[i].name, "%s", names[i]);
        h.member[i].start = lseek(out, 0, SEEK_CUR); // where are we?
        while ((got = read(in, buffer, sizeof buffer)) > 0) {
            if (write(out, buffer, (size_t)got) != got) {
                die("write");
            }
            h.member[i].size += got;
        }
        close(in);
    }
    lseek(out, 0, SEEK_SET); // back to the beginning: now the header is complete
    write(out, &h, sizeof h);
    close(out);
}

// --8<-- [end:create]

// --8<-- [start:extract]
// Copies one member into `to`, at most `size` bytes; returns how many, or -1 if it is not there.
static ssize_t extract(const char *archive, const char *name, char *to, size_t size) {
    header_t h;
    ssize_t got = -1;
    int in = open(archive, O_RDONLY);
    if (in == -1 || read(in, &h, sizeof h) != sizeof h || strcmp(h.magic, "so-tar") != 0) {
        die("not one of our archives");
    }
    for (int i = 0; i < h.files && i < MAX_FILES; i++) {
        printf("%-6s start %lld, %lld bytes\n", h.member[i].name, (long long)h.member[i].start,
               (long long)h.member[i].size);
        if (strcmp(h.member[i].name, name) == 0) {
            size_t wanted = (size_t)h.member[i].size < size ? (size_t)h.member[i].size : size;
            got = pread(in, to, wanted, h.member[i].start); // straight there: no other file is read
        }
    }
    close(in);
    return got;
}

// --8<-- [end:extract]

static void put(const char *name, const char *text) {
    int fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd == -1) {
        die(name);
    }
    write(fd, text, strlen(text));
    close(fd);
}

int main(void) {
    char dir[] = "/tmp/so-tar-XXXXXX", text[32] = {0};
    if (mkdtemp(dir) == NULL || chdir(dir) == -1) {
        die("mkdtemp");
    }
    put("a.txt", "first file");
    put("b.txt", "second one");
    create("both.tar", (const char *const[]){"a.txt", "b.txt"}, 2);
    ssize_t n = extract("both.tar", "b.txt", text, sizeof text - 1);
    printf("b.txt: \"%s\"\n", text);
    unlink("a.txt");
    unlink("b.txt");
    unlink("both.tar");
    chdir("/");
    rmdir(dir);
    expect(n == 10 && strcmp(text, "second one") == 0, "content extracted");
}
