// Memory costs when it is touched for the first time: 20000 pages against one page 20000 times.
#include <sys/mman.h>
#include <sys/resource.h>
#include <time.h>
#include <unistd.h>

#include "../common.h"

static long faults(void) {
    struct rusage u;
    getrusage(RUSAGE_SELF, &u);
    return u.ru_minflt + u.ru_majflt;
}

// --8<-- [start:touch]
enum { PAGES = 20000 };

// Writes PAGES times, moving forward by `step` bytes every time; returns the page faults.
static long write_all(volatile char *p, size_t step, const char *what) {
    struct timespec a, b;
    long before = faults();
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (size_t i = 0; i < PAGES; i++) {
        p[i * step] = 'f';
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    long n = faults() - before;
    printf("%s %5ld faults, %.0f us\n", what, n,
           (double)(b.tv_sec - a.tv_sec) * 1e6 + (double)(b.tv_nsec - a.tv_nsec) / 1e3);
    return n;
}

int main(void) {
    size_t page = (size_t)sysconf(_SC_PAGESIZE);
    char *p = mmap(NULL, PAGES * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) {
        die("mmap");
    }
    long same = write_all(p, 0, "same page, 20000 times: ");
    long first = write_all(p, page, "20000 pages, first time:");
    long again = write_all(p, page, "20000 pages, again:     ");
    // --8<-- [end:touch]
    // The first round also counts a few faults of the program itself, for its code and stack.
    expect(same < 10 && first > same && first > again, "only the first touch faults");
    munmap(p, PAGES * page);
}
