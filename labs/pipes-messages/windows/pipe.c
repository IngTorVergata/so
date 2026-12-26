// An anonymous pipe that becomes the standard output of a child process.
#include "../../common-win.h"

int main(void) {
    // --8<-- [start:pipe]
    HANDLE rd, wr;
    SECURITY_ATTRIBUTES sa = {.nLength = sizeof sa, .bInheritHandle = TRUE};
    if (!CreatePipe(&rd, &wr, &sa, 0)) {
        die("CreatePipe");
    }
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0); // the child needs only the write end

    STARTUPINFOA si = {.cb = sizeof si, .dwFlags = STARTF_USESTDHANDLES};
    PROCESS_INFORMATION pi;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = wr;
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    char line[] = "cmd /c echo hello from cmd";
    if (!CreateProcessA(NULL, line, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) { // TRUE: inherit
        die("CreateProcess");
    }
    CloseHandle(wr); // as on UNIX: a writer left open means that the end never comes

    char buffer[64];
    DWORD n;
    while (ReadFile(rd, buffer, sizeof buffer, &n, NULL) && n > 0) { // fails with ERROR_BROKEN_PIPE
        fwrite(buffer, 1, n, stdout);
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    // --8<-- [end:pipe]
    CloseHandle(rd);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
}
