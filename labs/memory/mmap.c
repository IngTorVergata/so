// Pages mapped and pages in memory are two different things; private and shared mappings behave
// differently.
#include <signal.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:faults]
static long minor_faults(void) {
    struct rusage u;
    getrusage(RUSAGE_SELF, &u);
    return u.ru_minflt;
}

static void materialise(void) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE), pages = 1000;
    char *p = mmap(NULL, pages * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) { // (void *)-1, not NULL
        die("mmap");
    }
    long before = minor_faults();
    for (size_t i = 0; i < pages; i++) {
        p[i * page] = 1; // the first write to each page makes the kernel find a frame for it
    }
    printf("page of %zu bytes, %zu pages written: %ld faults\n", page, pages,
           minor_faults() - before);
    munmap(p, pages * page);
}

// --8<-- [end:faults]

int main(void) {
    materialise();

    // --8<-- [start:shared]
    int *mine =
        mmap(NULL, sizeof *mine, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    int *ours = mmap(NULL, sizeof *ours, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (mine == MAP_FAILED || ours == MAP_FAILED) {
        die("mmap");
    }
    pid_t pid = fork();
    if (pid == 0) {
        *mine = 1; // copy on write: a new frame, only for the child
        *ours = 1; // the same frame for both
        _exit(0);
    }
    waitpid(pid, NULL, 0);
    printf("written by the child: private %d, shared %d\n", *mine, *ours);
    // --8<-- [end:shared]
    expect(*mine == 0 && *ours == 1, "private and shared");

    // --8<-- [start:protect]
    int status;
    fflush(stdout); // or the child would inherit the text still in the buffer, and print it again
    pid = fork();
    if (pid == 0) {
        mprotect(ours, sizeof *ours, PROT_READ);
        printf("read-only page, reading: %d\n", *ours);
        fflush(stdout);
        *ours = 2; // the MMU stops the write, the kernel sends a signal
        _exit(0);
    }
    waitpid(pid, &status, 0);
    printf("writing: killed by signal %d\n", WIFSIGNALED(status) ? WTERMSIG(status) : 0);
    // --8<-- [end:protect]
    expect(WIFSIGNALED(status), "write on a read-only page");
}
