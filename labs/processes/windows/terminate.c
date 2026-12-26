// TerminateProcess ends another process and chooses its exit code: there are no signals to handle.
#include "../../common-win.h"

int main(int argc, char *argv[]) {
    (void)argv;
    if (argc > 1) { // child
        printf("child: waiting for ever\n");
        fflush(stdout);
        Sleep(INFINITE);
    }
    char program[MAX_PATH], line[MAX_PATH + 16];
    STARTUPINFOA si = {.cb = sizeof si};
    PROCESS_INFORMATION pi;
    DWORD code;
    GetModuleFileNameA(NULL, program, sizeof program);
    snprintf(line, sizeof line, "\"%s\" child", program);
    if (!CreateProcessA(program, line, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        die("CreateProcess");
    }
    // --8<-- [start:terminate]
    DWORD waited = WaitForSingleObject(pi.hProcess, 500); // at most half a second
    GetExitCodeProcess(pi.hProcess, &code);
    printf("%s, code %lu\n", waited == WAIT_TIMEOUT ? "still running" : "ended",
           (unsigned long)code);              // STILL_ACTIVE, that is 259
    if (!TerminateProcess(pi.hProcess, 33)) { // the child cannot refuse, nor clean up
        die("TerminateProcess");
    }
    WaitForSingleObject(pi.hProcess, INFINITE); // the request returns before the end
    GetExitCodeProcess(pi.hProcess, &code);
    printf("ended, code %lu\n", (unsigned long)code);
    // --8<-- [end:terminate]
    expect(waited == WAIT_TIMEOUT && code == 33, "code chosen by the parent");
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
}
