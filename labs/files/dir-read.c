// A directory is a list of names with an i-node number: what `ls -a` reads.
#include <dirent.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    char name[] = "/tmp/so-dir-XXXXXX";
    int entries = 0;
    if (mkdtemp(name) == NULL || chdir(name) == -1) {
        die("mkdtemp");
    }
    close(open("notes.txt", O_CREAT | O_WRONLY, 0600));
    link("notes.txt", "copy.txt"); // a second name for the same i-node

    // --8<-- [start:dir]
    ino_t notes = 0, copy = 0;
    DIR *d = opendir("."); // a stream over the directory, like fopen for a file
    if (d == NULL) {
        die("opendir");
    }
    for (struct dirent *e; (e = readdir(d)) != NULL;) { // in no particular order
        entries++;
        if (strcmp(e->d_name, "notes.txt") == 0) {
            notes = e->d_ino;
        } else if (strcmp(e->d_name, "copy.txt") == 0) {
            copy = e->d_ino;
        }
    }
    closedir(d);
    printf("%d entries: . and .. are there too\n", entries);
    printf("notes.txt and copy.txt: %s i-node\n", notes == copy ? "same" : "different");
    // --8<-- [end:dir]
    unlink("notes.txt");
    unlink("copy.txt");
    chdir("/");
    rmdir(name);
    expect(entries == 4 && notes != 0 && notes == copy, "entries");
}
