// A name is only an entry of a directory that points to an i-node: a file can have many, or none.
#include <dirent.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../common.h"

static void links_of(int fd, const char *when, unsigned wanted) {
    struct stat st;
    if (fstat(fd, &st) == -1) {
        die("fstat");
    }
    printf("%-22s %u names\n", when, (unsigned)st.st_nlink);
    expect(st.st_nlink == wanted, when);
}

int main(void) {
    char dir[] = "/tmp/so-links-XXXXXX", buffer[8] = {0};
    if (mkdtemp(dir) == NULL || chdir(dir) == -1) {
        die("mkdtemp");
    }
    // --8<-- [start:links]
    int fd = open("one", O_RDWR | O_CREAT | O_EXCL, 0600); // O_EXCL: fail if it already exists
    write(fd, "data", 4);
    links_of(fd, "after open", 1);
    link("one", "two"); // hard link: another name for the same i-node
    links_of(fd, "after link", 2);
    symlink("one", "soft"); // symbolic link: a file that contains a path
    links_of(fd, "after symlink", 2);

    DIR *d = opendir(".");
    for (struct dirent *e; (e = readdir(d)) != NULL;) {
        if (e->d_name[0] != '.') {
            printf("  i-node %llu  %s\n", (unsigned long long)e->d_ino, e->d_name);
        }
    }
    closedir(d);

    unlink("one");
    unlink("two");
    links_of(fd, "after two unlink", 0); // no names left, but the session keeps the data alive
    pread(fd, buffer, 4, 0);
    printf("still readable: %s; soft is %s\n", buffer, access("soft", F_OK) ? "dangling" : "valid");
    close(fd); // now the i-node and its blocks are free
    // --8<-- [end:links]
    expect(strcmp(buffer, "data") == 0, "data after unlink");
    unlink("soft");
    rmdir(dir);
}
