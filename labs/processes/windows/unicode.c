// Two versions of every function with a string: A for char, W for wchar_t. TCHAR chooses for you.
#define UNICODE  // for windows.h: CreateFile means CreateFileW
#define _UNICODE // for tchar.h: _tcslen means wcslen
#include "../../common-win.h"

#include <string.h>
#include <tchar.h>

int main(void) {
    // --8<-- [start:unicode]
    const char *narrow = "Tor Vergata";
    const wchar_t *wide = L"Tor Vergata";
    const TCHAR *either = TEXT("Tor Vergata"); // here L"...", without UNICODE "..."

    printf("char:    %zu characters, %zu bytes\n", strlen(narrow), strlen(narrow) * sizeof *narrow);
    printf("wchar_t: %zu characters, %zu bytes\n", wcslen(wide), wcslen(wide) * sizeof *wide);
    printf("TCHAR is %zu bytes, %zu characters\n", sizeof(TCHAR), _tcslen(either));

    char back[32]; // a wide string must be converted before it is handed to an A function
    int n = WideCharToMultiByte(CP_UTF8, 0, wide, -1, back, sizeof back, NULL, NULL);
    printf("converted: %s, %d bytes with the final 0\n", back, n);
    // --8<-- [end:unicode]
    expect(sizeof(TCHAR) == 2 && n == 12 && strcmp(back, narrow) == 0, "conversion");
}
