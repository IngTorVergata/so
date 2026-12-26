// A tiny editor: a window with a text box and two buttons, all driven by messages. With -i the
// window is shown; otherwise the program presses its own buttons.
#include <string.h>

#include "../../common-win.h"

// --8<-- [start:procedure]
enum { LOAD = 1, STORE = 2, TEXT_SIZE = 256 }; // identifiers of the two buttons

static HWND text_box;
static UINT quit_message; // number agreed through a name, the same in every process
static char file[TEXT_SIZE] = "saved text"; // plays the part of the file

static LRESULT CALLBACK on_message(HWND window, UINT type, WPARAM w, LPARAM l) {
    if (type == quit_message || type == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    if (type == WM_COMMAND && HIWORD(w) == BN_CLICKED) { // a button sends this to its parent
        if (LOWORD(w) == LOAD) {
            SendMessageA(text_box, WM_SETTEXT, 0, (LPARAM)file);
        } else if (LOWORD(w) == STORE) {
            SendMessageA(text_box, WM_GETTEXT, sizeof file, (LPARAM)file);
        }
        return 0;
    }
    return DefWindowProcA(window, type, w, l); // moving, resizing, painting...
}

// --8<-- [end:procedure]

int main(int argc, char *argv[]) {
    int interactive = argc > 1 && strcmp(argv[1], "-i") == 0;
    // --8<-- [start:windows]
    HINSTANCE me = GetModuleHandleA(NULL);
    WNDCLASSA class = {.lpfnWndProc = on_message, .lpszClassName = "so-editor", .hInstance = me};
    quit_message = RegisterWindowMessageA("so-editor-quit");
    if (quit_message == 0 || !RegisterClassA(&class)) {
        die("RegisterClass");
    }
    HWND window = CreateWindowA("so-editor", "Editor", WS_OVERLAPPEDWINDOW, 100, 100, 420, 260,
                                NULL, NULL, me, NULL);
    // Buttons and text boxes are windows too, of classes that already exist.
    HWND load = CreateWindowA("BUTTON", "Load", WS_CHILD | WS_VISIBLE, 10, 10, 80, 30, window,
                              (HMENU)LOAD, me, NULL);
    HWND store = CreateWindowA("BUTTON", "Store", WS_CHILD | WS_VISIBLE, 100, 10, 80, 30, window,
                               (HMENU)STORE, me, NULL);
    text_box = CreateWindowA("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE, 10, 50,
                             380, 150, window, NULL, me, NULL);
    if (window == NULL || load == NULL || store == NULL || text_box == NULL) {
        die("CreateWindow");
    }
    // --8<-- [end:windows]
    char seen[TEXT_SIZE];
    if (interactive) {
        ShowWindow(window, SW_SHOWNORMAL);
    } else {
        SendMessageA(load, BM_CLICK, 0, 0); // as if the mouse had pressed it
        SendMessageA(text_box, WM_GETTEXT, sizeof seen, (LPARAM)seen);
        printf("after Load the box contains \"%s\"\n", seen);
        SendMessageA(text_box, WM_SETTEXT, 0, (LPARAM) "changed by hand");
        SendMessageA(store, BM_CLICK, 0, 0);
        printf("after Store the file contains \"%s\"\n", file);
        PostMessageA(window, quit_message, 0, 0); // HWND_BROADCAST would reach every program
    }
    MSG m;
    while (GetMessageA(&m, NULL, 0, 0) > 0) {
        TranslateMessage(&m); // keys become characters
        DispatchMessageA(&m);
    }
    if (!interactive) {
        expect(strcmp(seen, "saved text") == 0 && strcmp(file, "changed by hand") == 0, "buttons");
    }
}
