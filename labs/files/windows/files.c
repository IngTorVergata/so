// CreateFile opens and creates; ReadFile, WriteFile and SetFilePointer work on the handle.
#include <string.h>

#include "../../common-win.h"

int main(void) {
    // --8<-- [start:files]
    char buffer[16] = {0};
    DWORD n;
    HANDLE f = CreateFileA("so-lab.txt", GENERIC_READ | GENERIC_WRITE,
                           FILE_SHARE_READ, // others may open it, but only to read
                           NULL,            // default security, handle not inheritable
                           CREATE_ALWAYS,   // like O_CREAT | O_TRUNC
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) { // not NULL, unlike other functions
        die("CreateFile");
    }
    if (!WriteFile(f, "abcdef", 6, &n, NULL)) {
        die("WriteFile");
    }
    if (SetFilePointer(f, 2, NULL, FILE_BEGIN) == INVALID_SET_FILE_POINTER) { // like lseek
        die("SetFilePointer");
    }
    if (!ReadFile(f, buffer, sizeof buffer - 1, &n,
                  NULL)) { // success with n == 0 is the end of file
        die("ReadFile");
    }
    printf("from offset 2: \"%s\" (%lu bytes)\n", buffer, (unsigned long)n);
    expect(n == 4 && strcmp(buffer, "cdef") == 0, "bytes read");
    CloseHandle(f);
    DeleteFileA("so-lab.txt");
    // --8<-- [end:files]
}
