// Redirecting the standard output: SetStdHandle changes what GetStdHandle will return.
#include <string.h>

#include "../../common-win.h"

int main(void) {
    char back[16] = {0};
    DWORD n;
    // --8<-- [start:redirect]
    HANDLE terminal = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE f = CreateFileA("so-redirect.txt", GENERIC_READ | GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE || !SetStdHandle(STD_OUTPUT_HANDLE, f)) {
        die("SetStdHandle");
    }
    // The same call as before, but now it writes in the file. printf had already taken its handle.
    WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), "to the file", 11, &n, NULL);
    SetStdHandle(STD_OUTPUT_HANDLE, terminal); // back to the terminal
    // --8<-- [end:redirect]
    SetFilePointer(f, 0, NULL, FILE_BEGIN);
    ReadFile(f, back, sizeof back - 1, &n, NULL);
    CloseHandle(f);
    DeleteFileA("so-redirect.txt");
    printf("in the file: %s\n", back);
    expect(strcmp(back, "to the file") == 0, "redirected output");
}
