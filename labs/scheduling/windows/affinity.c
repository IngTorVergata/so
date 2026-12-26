// The affinity mask: one bit for every CPU the process may use.
#include "../../common-win.h"

int main(void) {
    // --8<-- [start:affinity]
    DWORD_PTR mine, all;
    if (!GetProcessAffinityMask(GetCurrentProcess(), &mine, &all)) {
        die("GetProcessAffinityMask");
    }
    DWORD_PTR first = mine & (~mine + 1); // only the lowest bit that is set
    printf("allowed %#llx of %#llx\n", (unsigned long long)mine, (unsigned long long)all);
    if (!SetProcessAffinityMask(GetCurrentProcess(), first)) { // children inherit it
        die("SetProcessAffinityMask");
    }
    Sleep(0); // gives up the CPU: from here on we run only there
    printf("now on CPU %lu, the only one allowed\n", (unsigned long)GetCurrentProcessorNumber());
    // --8<-- [end:affinity]
    expect((first >> GetCurrentProcessorNumber()) == 1, "running on the chosen CPU");
}
