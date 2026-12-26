// Console events (Ctrl-C and similar) run a callback in a new thread, instead of interrupting the
// main one.
#include "../../common-win.h"

// --8<-- [start:console]
static HANDLE arrived;
static DWORD handler_thread;

static BOOL WINAPI on_event(DWORD type) {
    if (type != CTRL_BREAK_EVENT) {
        return FALSE; // not handled: the next handler of the chain, in the end ExitProcess
    }
    handler_thread = GetCurrentThreadId();
    SetEvent(arrived);
    return TRUE;
}

static int receiver(HANDLE ready) {
    arrived = CreateEventA(NULL, FALSE, FALSE, NULL);
    if (arrived == NULL || !SetConsoleCtrlHandler(on_event, TRUE)) { // TRUE adds, FALSE removes
        die("SetConsoleCtrlHandler");
    }
    SetEvent(ready); // from now on the parent can send the event
    if (WaitForSingleObject(arrived, 10000) != WAIT_OBJECT_0) {
        return 1;
    }
    printf("event handled by another thread: %s\n",
           handler_thread != GetCurrentThreadId() ? "yes" : "no");
    return 0;
}

// --8<-- [end:console]

int main(int argc, char *argv[]) {
    // The child sets this event when its handler is in place.
    HANDLE ready = CreateEventA(NULL, FALSE, FALSE, "so-lab-ready");
    if (ready == NULL) {
        die("CreateEvent");
    }
    if (argc > 1) {
        (void)argv;
        return receiver(ready);
    }
    char program[MAX_PATH], line[MAX_PATH + 16];
    STARTUPINFOA si = {.cb = sizeof si};
    PROCESS_INFORMATION pi;
    DWORD code;
    GetModuleFileNameA(NULL, program, sizeof program);
    snprintf(line, sizeof line, "\"%s\" child", program);
    // --8<-- [start:send]
    // A new group, identified by the pid of the child: the event must not reach us and our shell
    // too.
    if (!CreateProcessA(program, line, NULL, NULL, FALSE, CREATE_NEW_PROCESS_GROUP, NULL, NULL, &si,
                        &pi)) {
        die("CreateProcess");
    }
    WaitForSingleObject(ready, 10000);
    if (!GenerateConsoleCtrlEvent(CTRL_BREAK_EVENT, pi.dwProcessId)) { // like kill, for the console
        die("GenerateConsoleCtrlEvent");
    }
    // --8<-- [end:send]
    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &code);
    expect(code == 0, "event received by the child");
}
