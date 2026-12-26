// One thread at a time inserts a string in order; waiting on its handle keeps the turns.
#include <string.h>

#include "../../common-win.h"

// --8<-- [start:sort]
static const char *sorted[16];
static int count;

static DWORD WINAPI insert(LPVOID arg) {
    const char *text = arg;
    int i = count++;
    for (; i > 0 && strcmp(sorted[i - 1], text) > 0; i--) {
        sorted[i] = sorted[i - 1];
    }
    sorted[i] = text;
    return 0;
}

int main(void) {
    const char *input[] = {"pear", "apple", "plum", "fig"};
    for (int i = 0; i < 4; i++) {
        HANDLE t = CreateThread(NULL, 0, insert, (LPVOID)input[i], 0, NULL);
        if (t == NULL) {
            die("CreateThread");
        }
        WaitForSingleObject(t, INFINITE); // like pthread_join
        CloseHandle(t);                   // the thread is over, its handle was not
    }
    for (int i = 0; i < count; i++) {
        printf("%s ", sorted[i]);
    }
    printf("\n");
    // --8<-- [end:sort]
    expect(count == 4 && strcmp(sorted[0], "apple") == 0 && strcmp(sorted[3], "plum") == 0,
           "order");
}
