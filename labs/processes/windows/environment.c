// The environment block: "NAME=value" strings one after another, closed by an empty one.
#include <string.h>

#include "../../common-win.h"

// --8<-- [start:environment]
static int print_environment(void) {
    int n = 0;
    char *block = GetEnvironmentStringsA(); // one block, not an array of pointers as on UNIX
    if (block == NULL) {
        die("GetEnvironmentStrings");
    }
    for (char *v = block; *v != '\0'; v += strlen(v) + 1) {
        printf("child: %s\n", v);
        n++;
    }
    FreeEnvironmentStringsA(block);
    return n;
}

int main(int argc, char *argv[]) {
    (void)argv;
    if (argc > 1) {
        ExitProcess((UINT)print_environment());
    }
    char program[MAX_PATH], line[MAX_PATH + 16], block[] = "COURSE=so\0YEAR=2\0"; // and a final 0
    STARTUPINFOA si = {.cb = sizeof si};
    PROCESS_INFORMATION pi;
    DWORD code;
    GetModuleFileNameA(NULL, program, sizeof program);
    snprintf(line, sizeof line, "\"%s\" child", program);
    if (!CreateProcessA(program, line, NULL, NULL, FALSE, 0, block, NULL, &si, &pi)) {
        die("CreateProcess"); // block instead of NULL: the child does not inherit ours
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &code);
    // --8<-- [end:environment]
    printf("the child found %lu variables\n", (unsigned long)code);
    expect(code == 2, "variables of the child");
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
}
