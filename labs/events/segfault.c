// A SIGSEGV handler that repairs the cause: it receives the address of the fault and opens the
// page.
#include <signal.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:segv]
static char *page;
static size_t size;
static volatile sig_atomic_t faults;

static void on_fault(int sig, siginfo_t *info, void *context) {
    (void)sig;
    (void)context;
    char *address = info->si_addr; // where the forbidden access was
    if (address < page || address >= page + size) {
        _exit(
            EXIT_FAILURE); // not ours: a real bug. Returning would repeat the instruction for ever
    }
    faults++;
    mprotect(page, size, PROT_READ | PROT_WRITE); // now the instruction can be repeated
}

int main(void) {
    struct sigaction act;
    size = (size_t)sysconf(_SC_PAGESIZE);
    page = mmap(NULL, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (page == MAP_FAILED) {
        die("mmap");
    }
    memset(&act, 0, sizeof act);
    act.sa_sigaction = on_fault;
    act.sa_flags = SA_SIGINFO; // the handler with three arguments
    sigaction(SIGSEGV, &act, NULL);
    sigaction(SIGBUS, &act, NULL); // macOS uses this one for protected pages

    page[5] = 'x'; // fault, handler, then the same write again: this time it works
    printf("page[5] = %c after %d fault\n", page[5], (int)faults);
    expect(page[5] == 'x' && faults == 1, "fault repaired");
}

// --8<-- [end:segv]
