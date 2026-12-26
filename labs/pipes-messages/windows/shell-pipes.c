// A shell that understands `a | b | c` on Windows: the handles are given to CreateProcess.
#include <string.h>

#include "../../common-win.h"

// --8<-- [start:shell]
enum { MAX_COMMANDS = 8 };

// Runs the pipeline and returns the exit code of the last command.
static DWORD run(char *line) {
    HANDLE processes[MAX_COMMANDS], input = GetStdHandle(STD_INPUT_HANDLE);
    DWORD n = 0, code = 0;
    char *command = line;
    while (command != NULL && n < MAX_COMMANDS) {
        char *bar = strchr(command, '|'), *next = bar == NULL ? NULL : bar + 1;
        if (bar != NULL) {
            *bar = '\0';
        }
        SECURITY_ATTRIBUTES sa = {.nLength = sizeof sa, .bInheritHandle = TRUE};
        HANDLE rd = NULL, wr = GetStdHandle(STD_OUTPUT_HANDLE); // the last one: our own output
        if (next != NULL) {
            if (!CreatePipe(&rd, &wr, &sa, 0)) {
                die("CreatePipe");
            }
            SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0); // not for this child...
        }
        STARTUPINFOA si = {.cb = sizeof si, .dwFlags = STARTF_USESTDHANDLES};
        PROCESS_INFORMATION pi;
        si.hStdInput = input;
        si.hStdOutput = wr;
        si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
        if (!CreateProcessA(NULL, command, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
            die(command);
        }
        CloseHandle(pi.hThread);
        processes[n++] = pi.hProcess;
        if (next != NULL) {
            CloseHandle(wr);
            SetHandleInformation(rd, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT); // ...for the next
        }
        if (n > 1) {
            CloseHandle(input);
        }
        input = rd;
        command = next;
    }
    WaitForMultipleObjects(n, processes, TRUE, INFINITE); // TRUE: all of them
    GetExitCodeProcess(processes[n - 1], &code);
    for (DWORD i = 0; i < n; i++) {
        CloseHandle(processes[i]);
    }
    return code;
}

// --8<-- [end:shell]

int main(int argc, char *argv[]) {
    char line[256];
    if (argc > 1 && strcmp(argv[1], "-i") == 0) { // interactive
        while (printf("> "), fflush(stdout), fgets(line, sizeof line, stdin) != NULL) {
            line[strcspn(line, "\n")] = '\0';
            if (line[0] != '\0') {
                run(line);
            }
        }
        return 0;
    }
    char demo[] = "cmd /c echo hello|find \"hell\"|find \"hello\""; // 1 if find finds nothing
    expect(run(demo) == 0, "pipeline");
}
