// The nice value of a process, inherited by its children, and the CPUs it may run on.
#ifdef __linux__
#define _GNU_SOURCE
#include <sched.h>
#endif
#include <errno.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

int main(void) {
    // --8<-- [start:nice]
    int before = getpriority(PRIO_PROCESS, 0); // 0: the calling process
    errno = 0;
    if (nice(5) == -1 && errno != 0) { // -1 may be a legitimate nice value: look at errno
        die("nice");
    }
    int after = getpriority(PRIO_PROCESS, 0);
    pid_t pid = fork();
    if (pid == 0) {
        _exit(getpriority(PRIO_PROCESS, 0) == after ? 0 : 1);
    }
    int status;
    waitpid(pid, &status, 0);
    printf("nice %d -> %d, inherited by the child: %s\n", before, after,
           status == 0 ? "yes" : "no");
    if (setpriority(PRIO_PROCESS, 0, before) == -1) { // going back up is a privilege of root
        printf("setpriority: %s\n", strerror(errno));
    }
    // --8<-- [end:nice]
    expect(status == 0 && (after == before + 5 || after == 19 || after == 20), "nice");
#ifdef __linux__
    // --8<-- [start:affinity]
    cpu_set_t cpus;
    if (sched_getaffinity(0, sizeof cpus, &cpus) == -1) {
        die("sched_getaffinity");
    }
    int cpu = 0;
    while (!CPU_ISSET(cpu, &cpus)) { // the first CPU we are allowed on
        cpu++;
    }
    printf("allowed CPUs: %d, policy: %s\n", CPU_COUNT(&cpus),
           sched_getscheduler(0) == SCHED_OTHER ? "SCHED_OTHER" : "other");
    CPU_ZERO(&cpus);
    CPU_SET(cpu, &cpus);
    if (sched_setaffinity(0, sizeof cpus, &cpus) == -1) { // from now on, only there
        die("sched_setaffinity");
    }
    printf("running on CPU %d\n", sched_getcpu());
    // --8<-- [end:affinity]
    expect(sched_getcpu() == cpu, "affinity");
#endif
}
