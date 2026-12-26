// CreateThread, the exit code of a thread, thread-local storage.
#include "../../common-win.h"

// --8<-- [start:thread]
static _Thread_local int mine; // one instance for every thread; __declspec(thread) in Visual Studio

static DWORD WINAPI work(LPVOID arg) {
    mine = *(int *)arg;
    printf("thread %lu: argument %d\n", (unsigned long)GetCurrentThreadId(), mine);
    return (DWORD)(mine * 2); // the same as ExitThread(mine * 2)
}

int main(void) {
    int argument = 21;
    DWORD id, code;
    HANDLE t = CreateThread(NULL, 0, work, &argument, 0, &id); // 0: default stack, start at once
    if (t == NULL) {
        die("CreateThread");
    }
    WaitForSingleObject(t, INFINITE);
    GetExitCodeThread(t, &code);
    printf("thread %lu returned %lu, mine in main = %d\n", (unsigned long)id, (unsigned long)code,
           mine);
    expect(code == 42 && mine == 0, "exit code and thread-local variable");
    CloseHandle(t);
}

// --8<-- [end:thread]
