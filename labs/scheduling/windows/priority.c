// Priority class of the process, relative priority of the thread, affinity masks.
#include "../../common-win.h"

int main(void) {
    // --8<-- [start:priority]
    HANDLE process = GetCurrentProcess(), thread = GetCurrentThread();
    if (!SetPriorityClass(process, ABOVE_NORMAL_PRIORITY_CLASS)) { // base priority 10
        die("SetPriorityClass");
    }
    if (!SetThreadPriority(thread, THREAD_PRIORITY_LOWEST)) { // 2 below the base: 8
        die("SetThreadPriority");
    }
    printf("class %#lx, thread %+d\n", (unsigned long)GetPriorityClass(process),
           GetThreadPriority(thread));

    DWORD_PTR allowed, present;
    if (!GetProcessAffinityMask(process, &allowed, &present)) {
        die("GetProcessAffinityMask");
    }
    DWORD_PTR first = allowed & (~allowed + 1);  // lowest bit set: the first CPU we may use
    if (!SetThreadAffinityMask(thread, first)) { // must be a subset of the mask of the process
        die("SetThreadAffinityMask");
    }
    printf("running on CPU %lu\n", (unsigned long)GetCurrentProcessorNumber());
    // --8<-- [end:priority]
}
