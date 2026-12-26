// The program break: where the heap ends, and what is beyond it. Linux only.
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../../common.h"

// --8<-- [start:break]
extern char end; // from the linker: the first address after the bss

static int touch(char *address) { // which signal kills who writes there?
    int status;
    pid_t pid = fork();
    if (pid == 0) {
        *address = 1;
        _exit(0);
    }
    waitpid(pid, &status, 0);
    return WIFSIGNALED(status) ? WTERMSIG(status) : 0;
}

int main(void) {
    char *old = sbrk(0); // 0: just tell me where it is
    printf("the break is %s the end of the bss\n", old >= &end ? "after" : "before");
    if (sbrk(8192) == (void *)-1) {
        die("sbrk");
    }
    printf("moved by %td bytes\n", (char *)sbrk(0) - old);
    printf("inside: signal %d, far beyond: signal %d\n", touch(old + 100), touch(old + (1 << 20)));
    // --8<-- [end:break]
    expect(touch(old + 100) == 0 && touch(old + (1 << 20)) == SIGSEGV, "edge of the heap");
}
