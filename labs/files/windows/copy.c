// The copy command with handles instead of descriptors.
#include <string.h>

#include "../../common-win.h"

// --8<-- [start:copy]
static DWORD copy(const char *from, const char *to) {
    char buffer[4096];
    DWORD got, put, total = 0;
    HANDLE in = CreateFileA(from, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                            FILE_ATTRIBUTE_NORMAL, NULL);
    HANDLE out =
        CreateFileA(to, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (in == INVALID_HANDLE_VALUE || out == INVALID_HANDLE_VALUE) {
        die("CreateFile");
    }
    while (ReadFile(in, buffer, sizeof buffer, &got, NULL) && got > 0) { // 0: end of the file
        if (!WriteFile(out, buffer, got, &put, NULL) || put != got) {
            die("WriteFile");
        }
        total += put;
    }
    CloseHandle(in);
    CloseHandle(out);
    return total;
}

// --8<-- [end:copy]

int main(void) {
    HANDLE f = CreateFileA("so-from.txt", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    DWORD n;
    if (f == INVALID_HANDLE_VALUE || !WriteFile(f, "copied text", 11, &n, NULL)) {
        die("so-from.txt");
    }
    CloseHandle(f);
    DWORD total = copy("so-from.txt", "so-to.txt");
    printf("%lu bytes copied\n", (unsigned long)total);
    DeleteFileA("so-from.txt");
    DeleteFileA("so-to.txt");
    expect(total == 11, "bytes copied");
}
