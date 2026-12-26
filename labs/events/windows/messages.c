// Event messages: they wait in a queue until the thread asks for them. The window is never shown.
#include "../../common-win.h"

// --8<-- [start:messages]
enum { MY_MESSAGE = WM_APP + 1 };

static LRESULT CALLBACK on_message(HWND window, UINT type, WPARAM w, LPARAM l) {
    switch (type) {
    case MY_MESSAGE:
        printf("message with parameters %d and %d\n", (int)w, (int)l);
        PostQuitMessage(0); // GetMessage will return 0
        return 0;
    default:
        return DefWindowProcA(window, type, w, l); // everything else: the default behaviour
    }
}

int main(void) {
    WNDCLASSA class = {.lpfnWndProc = on_message, .lpszClassName = "so-lab"};
    class.hInstance = GetModuleHandleA(NULL);
    if (!RegisterClassA(&class)) {
        die("RegisterClass");
    }
    HWND window = CreateWindowA("so-lab", "", 0, 0, 0, 0, 0, NULL, NULL, class.hInstance, NULL);
    if (window == NULL) {
        die("CreateWindow");
    }
    PostMessageA(window, MY_MESSAGE, 1,
                 2); // puts it in the queue and returns; SendMessage would wait

    MSG m;
    while (GetMessageA(&m, NULL, 0, 0) > 0) { // the polling: blocks until there is a message
        DispatchMessageA(&m);                 // calls on_message
    }
}

// --8<-- [end:messages]
