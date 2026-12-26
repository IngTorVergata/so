// The nine permission bits, umask, chmod and the identity of the process.
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:mode]
// "rwxr-xr--" from the nine low bits of the mode.
static void mode_string(mode_t mode, char text[10]) {
    for (int i = 0; i < 9; i++) {
        text[i] = mode & (1u << (8 - i)) ? "rwxrwxrwx"[i] : '-';
    }
    text[9] = '\0';
}

// --8<-- [end:mode]

int main(void) {
    char name[64], text[10];
    struct stat st;
    snprintf(name, sizeof name, "/tmp/so-permissions-%d", (int)getpid());

    // --8<-- [start:umask]
    umask(027); // bits that new files will not have
    int fd = open(name, O_CREAT | O_EXCL | O_WRONLY, 0666);
    if (fd == -1 || fstat(fd, &st) == -1) {
        die(name);
    }
    mode_string(st.st_mode, text);
    printf("asked 0666, umask 027: %03o %s, owner %d\n", st.st_mode & 0777, text, (int)st.st_uid);
    expect((st.st_mode & 0777) == 0640, "umask");

    fchmod(fd, 0); // nobody can open it now, but this descriptor stays valid
    printf("write on the open descriptor: %zd byte\n", write(fd, "x", 1));
    if (open(name, O_RDONLY) == -1) {
        printf("open: %s\n", errno == EACCES ? "permission denied" : "other error");
    } else {
        printf("open: allowed, effective user id %d\n", (int)geteuid()); // root is not checked
    }
    // --8<-- [end:umask]
    close(fd);
    unlink(name);
}
