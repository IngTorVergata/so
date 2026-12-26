// On Windows reserving addresses and asking for memory are two explicit steps.
#include "../../common-win.h"

int main(void) {
    // --8<-- [start:virtual]
    SYSTEM_INFO info;
    DWORD old;
    GetSystemInfo(&info);
    SIZE_T page = info.dwPageSize;

    // Addresses only: nobody else will get them, but touching them is an access violation.
    char *base = VirtualAlloc(NULL, 100 * page, MEM_RESERVE, PAGE_NOACCESS);
    if (base == NULL) {
        die("reserve");
    }
    // The third page becomes usable; the frame arrives at the first access, as on UNIX.
    char *p = VirtualAlloc(base + 2 * page, page, MEM_COMMIT, PAGE_READWRITE);
    if (p == NULL) {
        die("commit");
    }
    p[0] = 'x';
    if (!VirtualProtect(p, page, PAGE_READONLY, &old)) { // like mprotect
        die("VirtualProtect");
    }
    printf("page of %lu bytes, content '%c', old protection %#lx\n", (unsigned long)page, p[0],
           (unsigned long)old);
    VirtualFree(base, 0, MEM_RELEASE); // the size must be 0: the whole reservation goes
    // --8<-- [end:virtual]
}
