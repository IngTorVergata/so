// Server and client of a named pipe, here two threads of the same program.
#include "../../common-win.h"

// --8<-- [start:named]
#define NAME "\\\\.\\pipe\\so-lab" // the prefix \\.\pipe\ is mandatory

static DWORD WINAPI client(LPVOID unused) {
    (void)unused;
    DWORD n;
    HANDLE p = CreateFileA(NAME, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    if (p == INVALID_HANDLE_VALUE) {
        die("client");
    }
    WriteFile(p, "hello", 5, &n, NULL);
    CloseHandle(p);
    return 0;
}

int main(void) {
    char buffer[16] = {0};
    DWORD n;
    HANDLE p = CreateNamedPipeA(NAME, PIPE_ACCESS_INBOUND, PIPE_TYPE_BYTE | PIPE_WAIT,
                                1,           // instances: how many clients at the same time
                                512, 512, 0, // buffers and default timeout
                                NULL);
    if (p == INVALID_HANDLE_VALUE) {
        die("CreateNamedPipe");
    }
    HANDLE t = CreateThread(NULL, 0, client, NULL, 0, NULL);
    // The client may have connected already: that is not an error.
    if (!ConnectNamedPipe(p, NULL) && GetLastError() != ERROR_PIPE_CONNECTED) {
        die("ConnectNamedPipe");
    }
    ReadFile(p, buffer, sizeof buffer - 1, &n, NULL);
    printf("server received: %s\n", buffer);
    expect(n == 5, "five bytes");
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
    CloseHandle(p); // the last handle closed removes the pipe
}

// --8<-- [end:named]
