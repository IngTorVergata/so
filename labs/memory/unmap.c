// munmap works on pages, not on whole mappings: here only the first of three pages goes away.
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    int status;
    // --8<-- [start:unmap]
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    char *p = mmap(NULL, 3 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED || munmap(p, page) == -1) { // the mapping now starts one page later
        die("mmap");
    }
    strcpy(p + page, "still here");
    printf("second page: %s\n", p + page);
    fflush(stdout);

    pid_t pid = fork();
    if (pid == 0) {
        *(volatile char *)p = 1; // no page there any more
        _exit(0);
    }
    waitpid(pid, &status, 0);
    printf("first page:  %s\n", WIFSIGNALED(status) ? "killed by a signal" : "still writable");
    // --8<-- [end:unmap]
    expect(WIFSIGNALED(status), "access to an unmapped page");
}
