// CreateProcess starts another program directly: there is no fork. The parent waits on the handle
// of the child.
#include "../../common-win.h"

// --8<-- [start:create]
int main(int argc, char *argv[]) {
    if (argc > 1) { // child: started below with an argument
        printf("child %lu: argument %s\n", (unsigned long)GetCurrentProcessId(), argv[1]);
        ExitProcess(7);
    }

    char program[MAX_PATH], line[MAX_PATH + 16];
    STARTUPINFOA si = {.cb = sizeof si}; // the size is mandatory
    PROCESS_INFORMATION pi;
    DWORD code;

    GetModuleFileNameA(NULL, program, sizeof program);
    snprintf(line, sizeof line, "\"%s\" hello", program); // the whole command line, not an array
    if (!CreateProcessA(program, line, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        die("CreateProcess");
    }
    if (WaitForSingleObject(pi.hProcess, INFINITE) == WAIT_FAILED) {
        die("WaitForSingleObject");
    }
    GetExitCodeProcess(pi.hProcess, &code); // STILL_ACTIVE if it had not ended
    printf("parent: child exited with %lu\n", (unsigned long)code);
    expect(code == 7, "exit code");
    CloseHandle(pi.hThread); // two handles, for the process and for its first thread
    CloseHandle(pi.hProcess);
}

// --8<-- [end:create]
