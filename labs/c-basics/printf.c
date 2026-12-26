// What printf returns, format strings chosen at run time, and why the user must never choose them.
#include <string.h>

#include "../common.h"

int main(void) {
    // --8<-- [start:printf]
    int printed = printf("%s", "Tor Vergata");
    printf(" is %d characters\n", printed); // the return value: how many were written

    const char *const row[] = {"%-6s|%4d\n", "%6s|%-4d|\n", "%.3s|%04d\n"};
    for (int i = 0; i < 3; i++) {
        printf(row[i], "roma", 42); // the format is an ordinary string
    }
    // --8<-- [end:printf]
    // --8<-- [start:format]
    unsigned secret = 0xc0de; // some value that happens to be where the next argument would be
    char input[] = "%x", leaked[32], safe[32];

    snprintf(leaked, sizeof leaked, input, secret); // the user's text used as the format
    snprintf(safe, sizeof safe, "%s", input);       // the user's text used as data
    printf("as a format: %s, as data: %s\n", leaked, safe);
    // --8<-- [end:format]
    expect(printed == 11 && strcmp(leaked, "c0de") == 0 && strcmp(safe, "%x") == 0, "formats");
}
