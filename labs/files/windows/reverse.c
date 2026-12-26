// Every new line goes to the beginning of the file: the others have to move, block by block.
#include <string.h>

#include "../../common-win.h"

// --8<-- [start:reverse]
// Writes `text` at the beginning; whatever is overwritten is written again further on.
static void push_front(HANDLE f, const char *text) {
    char buffer[2][32];
    DWORD size = (DWORD)strlen(text), got, put;
    int now = 0;
    memcpy(buffer[now], text, size);
    SetFilePointer(f, 0, NULL, FILE_BEGIN);
    while (size > 0) {
        // Save what is here, go back, write over it: the two buffers swap roles.
        if (!ReadFile(f, buffer[!now], size, &got, NULL)) {
            die("ReadFile");
        }
        SetFilePointer(f, -(LONG)got, NULL, FILE_CURRENT);
        if (!WriteFile(f, buffer[now], size, &put, NULL)) {
            die("WriteFile");
        }
        size = got; // 0 when the end of the file has been reached
        now = !now;
    }
}

// --8<-- [end:reverse]

int main(void) {
    char back[32] = {0};
    DWORD n;
    HANDLE f = CreateFileA("so-reverse.txt", GENERIC_READ | GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) {
        die("CreateFile");
    }
    push_front(f, "one\n");
    push_front(f, "two\n");
    push_front(f, "three\n");
    SetFilePointer(f, 0, NULL, FILE_BEGIN);
    ReadFile(f, back, sizeof back - 1, &n, NULL);
    CloseHandle(f);
    DeleteFileA("so-reverse.txt");
    printf("%s", back);
    expect(strcmp(back, "three\ntwo\none\n") == 0, "reverse order");
}
