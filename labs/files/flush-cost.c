// write ends when the data is in the buffer cache; fsync waits for the device.
#include <time.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:flush]
enum { TIMES = 200 };

// Microseconds for each of TIMES small writes, followed or not by fsync.
static double cost(int fd, int flush) {
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (int i = 0; i < TIMES; i++) {
        if (write(fd, "a line\n", 7) != 7) {
            die("write");
        }
        if (flush && fsync(fd) == -1) {
            die("fsync");
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    return ((double)(b.tv_sec - a.tv_sec) * 1e6 + (double)(b.tv_nsec - a.tv_nsec) / 1e3) / TIMES;
}

// --8<-- [end:flush]

int main(void) {
    char name[] = "/tmp/so-flush-XXXXXX";
    int fd = mkstemp(name);
    if (fd == -1) {
        die("mkstemp");
    }
    unlink(name);
    printf("write alone:      %.1f us\n", cost(fd, 0));
    printf("write and fsync:  %.1f us\n", cost(fd, 1));
    expect(lseek(fd, 0, SEEK_CUR) == 2 * TIMES * 7, "all the bytes written");
}
