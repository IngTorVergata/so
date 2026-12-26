// A mailslot: whole messages, one reader (who creates it) and any number of writers.
#include "../../common-win.h"

#define NAME "\\\\.\\mailslot\\so-lab"

int main(void) {
    // --8<-- [start:mailslot]
    char buffer[64] = {0};
    DWORD n;
    HANDLE box = CreateMailslotA(NAME, 0, // no limit to the size of a message
                                 1000,    // a read on an empty mailslot waits up to 1000 ms
                                 NULL);
    if (box == INVALID_HANDLE_VALUE) {
        die("CreateMailslot");
    }
    HANDLE out = CreateFileA(NAME, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (out == INVALID_HANDLE_VALUE) {
        die("CreateFile");
    }
    WriteFile(out, "one", 3, &n, NULL);
    WriteFile(out, "two", 3, &n, NULL);
    ReadFile(box, buffer, sizeof buffer - 1, &n, NULL); // one message, not six bytes
    printf("first message: %s\n", buffer);
    // --8<-- [end:mailslot]
    expect(n == 3, "one message at a time");
    CloseHandle(out);
    CloseHandle(box);
}
