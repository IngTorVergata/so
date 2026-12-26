// Shared memory on Windows is a file mapping, backed by a file or, as here, by the paging file.
#include "../../common-win.h"

int main(void) {
    // --8<-- [start:mapping]
    HANDLE m = CreateFileMappingA(INVALID_HANDLE_VALUE, // no file: the paging file
                                  NULL, PAGE_READWRITE, 0, 4096, "so-lab-mapping");
    if (m == NULL) {
        die("CreateFileMapping");
    }
    // Another process would do this: open by name, then map.
    HANDLE same = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "so-lab-mapping");
    if (same == NULL) {
        die("OpenFileMapping");
    }
    char *a = MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    char *b = MapViewOfFile(same, FILE_MAP_READ, 0, 0, 0); // 0 bytes: the whole mapping
    if (a == NULL || b == NULL) {
        die("MapViewOfFile");
    }
    snprintf(a, 4096, "same frames");
    printf("two addresses (%s), one content: %s\n", a == b ? "equal" : "different", b);
    expect(a[0] == 's' && b[0] == 's', "shared content");
    UnmapViewOfFile(a);
    UnmapViewOfFile(b);
    CloseHandle(same);
    CloseHandle(m); // no explicit removal: the last handle closed is enough
    // --8<-- [end:mapping]
}
