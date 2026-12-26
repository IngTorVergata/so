// so-calc: the exercises of the course from the command line. Without arguments it lists the
// commands.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../lib/disk.h"
#include "../lib/memory.h"
#include "../lib/mutex.h"
#include "../lib/sched.h"

enum { MAX_ITEMS = 256 };

_Noreturn static void fail(const char *message) {
    fprintf(stderr, "so-calc: %s (run so-calc without arguments for help)\n", message);
    exit(EXIT_FAILURE);
}

// A whole number between lo and hi, or the program ends.
static long long number(const char *text, long long lo, long long hi) {
    char *end;
    long long v = strtoll(text, &end, 10);
    if (end == text || *end != '\0' || v < lo || v > hi) {
        fprintf(stderr, "so-calc: \"%s\" is not a whole number from %lld to %lld\n", text, lo, hi);
        exit(EXIT_FAILURE);
    }
    return v;
}

static double real(const char *text) {
    char *end;
    double v = strtod(text, &end);
    if (end == text || *end != '\0' || !(v >= 0)) {
        fail("a number was expected");
    }
    return v;
}

// Position of `name` in a list of names that ends with NULL.
static int option(const char *name, const char *const names[]) {
    for (int i = 0; names[i] != NULL; i++) {
        if (strcmp(name, names[i]) == 0) {
            return i;
        }
    }
    fail("unknown policy");
}

// sched POLICY QUANTUM ARRIVAL:BURST...
static void sched(int argc, char *argv[]) {
    static const char *const names[] = {"fcfs", "rr", "spn", "srtn", "hrrn", "feedback", NULL};
    sched_policy_t policy = (sched_policy_t)option(argv[0], names);
    int first = policy == RR || policy == FEEDBACK ? 2 : 1, n = argc - first;
    int quantum = first == 2 ? (int)number(argv[1], 1, 10000) : 0;
    job_t job[MAX_JOBS];
    char gantt[161];
    double turnaround = 0, waiting = 0;

    if (n < 1 || n > MAX_JOBS) {
        fail("from 1 to 26 processes, each as ARRIVAL:BURST");
    }
    for (int i = 0; i < n; i++) {
        char *burst = strchr(argv[first + i], ':');
        if (burst == NULL) {
            fail("a process is ARRIVAL:BURST, for example 2:6");
        }
        *burst++ = '\0';
        job[i].arrival = (int)number(argv[first + i], 0, 10000);
        job[i].burst = (int)number(burst, 1, 10000);
    }
    int end = schedule(job, n, policy, quantum, gantt, sizeof gantt);
    puts("process  arrival  burst  finish  turnaround  waiting");
    for (int i = 0; i < n; i++) {
        int t = job[i].finish - job[i].arrival, w = t - job[i].burst;
        printf("%-7c  %7d  %5d  %6d  %10d  %7d\n", 'A' + i, job[i].arrival, job[i].burst,
               job[i].finish, t, w);
        turnaround += t;
        waiting += w;
    }
    printf("mean turnaround %.2f, mean waiting %.2f\n", turnaround / n, waiting / n);
    printf("CPU: %s%s\n", gantt, end >= (int)sizeof gantt ? "..." : "");
}

// pages POLICY FRAMES PAGE...
static void pages(int argc, char *argv[]) {
    static const char *const names[] = {"fifo", "lru", "opt", "clock", NULL};
    replacement_t policy = (replacement_t)option(argv[0], names);
    int frames = (int)number(argv[1], 1, MAX_FRAMES), n = argc - 2;
    int ref[MAX_ITEMS], fault[MAX_ITEMS];
    if (n < 1 || n > MAX_ITEMS) {
        fail("from 1 to 256 references");
    }
    for (int i = 0; i < n; i++) {
        ref[i] = (int)number(argv[i + 2], 0, 1000000);
    }
    int count = page_faults(ref, n, frames, policy, fault);
    for (int i = 0; i < n; i++) {
        printf("%d%s ", ref[i], fault[i] ? "*" : "");
    }
    printf("\n%d faults out of %d references (* fault)\n", count, n);
}

// disk POLICY HEAD TRACK...
static void disk(int argc, char *argv[]) {
    static const char *const names[] = {"fcfs", "sstf", "scan", "cscan", NULL};
    disk_policy_t policy = (disk_policy_t)option(argv[0], names);
    int track[MAX_REQUESTS], order[MAX_REQUESTS], n = argc - 2;
    int head = (int)number(argv[1], 0, 1000000);
    if (n < 1 || n > MAX_REQUESTS) {
        fail("from 1 to 64 requests");
    }
    for (int i = 0; i < n; i++) {
        track[i] = (int)number(argv[i + 2], 0, 1000000);
    }
    int crossed = disk_schedule(track, n, head, policy, order);
    printf("%d", head);
    for (int i = 0; i < n; i++) {
        printf(" -> %d", order[i]);
    }
    printf("\n%d tracks crossed, %.2f per request\n", crossed, (double)crossed / n);
}

// fit POLICY HOLES SIZE...   (HOLES as 100,500,200)
static void fit(int argc, char *argv[]) {
    static const char *const names[] = {"first", "next", "best", "worst", NULL};
    fit_t policy = (fit_t)option(argv[0], names);
    int hole[MAX_ITEMS], n = 0, last = 0;
    for (char *h = strtok(argv[1], ","); h != NULL && n < MAX_ITEMS; h = strtok(NULL, ",")) {
        hole[n++] = (int)number(h, 1, 1000000000);
    }
    if (n == 0) {
        fail("no holes");
    }
    for (int i = 2; i < argc; i++) {
        int size = (int)number(argv[i], 1, 1000000000);
        int chosen = place(hole, n, size, policy, &last);
        if (chosen < 0) {
            printf("%d: must wait, no hole is large enough;", size);
        } else {
            printf("%d: in hole %d;", size, chosen + 1);
        }
        printf(" left");
        for (int k = 0; k < n; k++) {
            printf(" %d", hole[k]);
        }
        puts("");
    }
}

// address ADDRESS PAGE_SIZE
static void address(int argc, char *argv[]) {
    (void)argc;
    long long a = number(argv[0], 0, 1LL << 62), size = number(argv[1], 1, 1LL << 30);
    printf("page %lld, offset %lld\n", a / size, a % size);
}

// inode BLOCK_SIZE ADDRESS_SIZE DIRECT [OFFSET]
static void inode(int argc, char *argv[]) {
    long long block = number(argv[0], 8, 1LL << 20), entry = number(argv[1], 1, 8);
    int direct = (int)number(argv[2], 0, 1000), per_block = (int)(block / entry);
    long long max = inode_max_blocks(direct, per_block);
    printf("%d addresses per block, largest file %lld blocks = %.0f bytes\n", per_block, max,
           (double)max * (double)block);
    if (argc > 3) {
        long long offset = number(argv[3], 0, 1LL << 62);
        int level = inode_level(offset / block, direct, per_block);
        if (level < 0) {
            puts("offset beyond the largest file");
        } else {
            printf("byte %lld is in block %lld: %d index blocks, %d reads in all\n", offset,
                   offset / block, level, level + 1);
        }
    }
}

// disk-time STARTUP PER_TRACK TRACKS RPM BYTES TRACK_BYTES
static void disk_time(int argc, char *argv[]) {
    (void)argc;
    if (real(argv[3]) == 0 || real(argv[5]) == 0) {
        fail("rpm and bytes per track must be positive");
    }
    printf("%.3f ms\n",
           disk_access_ms(real(argv[0]), real(argv[1]), (int)number(argv[2], 0, 1000000),
                          real(argv[3]), real(argv[4]), real(argv[5])));
}

// eat MEMORY FAULT_TIME FREQUENCY   (same unit of time)
static void eat(int argc, char *argv[]) {
    (void)argc;
    double memory = real(argv[0]), time = memory + real(argv[2]) * real(argv[1]);
    printf("%g, %.2f times the memory alone\n", time, time / memory);
}

static void mutex(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    puts("protocol        states  both inside  deadlock  waits for who does not enter");
    for (int p = 0; p < PROTOCOLS; p++) {
        verdict_t v = explore((protocol_t)p);
        printf("%-14s  %6d  %-11s  %-8s  %s\n", protocol_name[p], v.states,
               v.violation ? "yes" : "no", v.deadlock ? "yes" : "no", v.lockout ? "yes" : "no");
    }
}

static const struct {
    const char *name, *arguments, *description;
    int least; // arguments that cannot be missing
    void (*run)(int argc, char *argv[]);
} command[] = {
    {"sched", "fcfs|spn|srtn|hrrn ARRIVAL:BURST...", "CPU scheduling", 2, sched},
    {"sched", "rr|feedback QUANTUM ARRIVAL:BURST...", "the same, with time slices", 2, sched},
    {"pages", "fifo|lru|opt|clock FRAMES PAGE...", "page replacement", 3, pages},
    {"fit", "first|next|best|worst HOLE,HOLE,... SIZE...", "dynamic partitions", 3, fit},
    {"address", "ADDRESS PAGE_SIZE", "page number and offset", 2, address},
    {"eat", "MEMORY FAULT_TIME FREQUENCY", "effective access time", 3, eat},
    {"disk", "fcfs|sstf|scan|cscan HEAD TRACK...", "disk scheduling", 3, disk},
    {"disk-time", "STARTUP PER_TRACK TRACKS RPM BYTES TRACK_BYTES", "access time, in ms", 6,
     disk_time},
    {"inode", "BLOCK_SIZE ADDRESS_SIZE DIRECT [OFFSET]", "largest file, reads needed", 3, inode},
    {"mutex", "", "every interleaving of the software protocols", 0, mutex},
};

int main(int argc, char *argv[]) {
    size_t n = sizeof command / sizeof *command;
    for (size_t i = 0; argc > 1 && i < n; i++) {
        if (strcmp(argv[1], command[i].name) == 0) {
            if (argc - 2 < command[i].least) {
                fail("missing arguments");
            }
            command[i].run(argc - 2, argv + 2);
            return 0;
        }
    }
    puts("usage: so-calc COMMAND ARGUMENTS");
    for (size_t i = 0; i < n; i++) {
        printf("  %-9s %-47s %s\n", command[i].name, command[i].arguments, command[i].description);
    }
    return argc > 1; // an unknown command is an error, no command is a request for help
}
