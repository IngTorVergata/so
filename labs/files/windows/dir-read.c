// Reading a directory: FindFirstFile already gives the first entry, FindNextFile the others.
#include <string.h>

#include "../../common-win.h"

int main(void) {
    int entries = 0, folders = 0;
    CreateDirectoryA("so-dir", NULL);
    CreateDirectoryA("so-dir\\inner", NULL);
    HANDLE f = CreateFileA("so-dir\\notes.txt", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    CloseHandle(f);
    // --8<-- [start:dir]
    WIN32_FIND_DATAA e;
    HANDLE d = FindFirstFileA("so-dir\\*", &e); // a pattern, not the name of a directory
    if (d == INVALID_HANDLE_VALUE) {
        die("FindFirstFile");
    }
    do {
        int folder = (e.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        printf("%-10s %s\n", e.cFileName, folder ? "directory" : "file");
        entries++;
        folders += folder;
    } while (FindNextFileA(d, &e));
    if (GetLastError() != ERROR_NO_MORE_FILES) { // the end is an error like the others
        die("FindNextFile");
    }
    FindClose(d); // not CloseHandle
    // --8<-- [end:dir]
    DeleteFileA("so-dir\\notes.txt");
    RemoveDirectoryA("so-dir\\inner");
    RemoveDirectoryA("so-dir");
    expect(entries == 4 && folders == 3, "., .., inner and notes.txt");
}
