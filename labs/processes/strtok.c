// strtok cuts the string it receives: the separators become terminators.
#include <string.h>

#include "../common.h"

int main(void) {
    // --8<-- [start:strtok]
    char line[] = "ls  -l /tmp"; // an array: a string literal could not be modified
    char *place, *word[8];
    int n = 0;

    for (char *w = strtok_r(line, " ", &place); w != NULL; w = strtok_r(NULL, " ", &place)) {
        word[n++] = w;
        printf("word %d at byte %td: %s\n", n, w - line, w);
    }
    printf("the line is now \"%s\"\n", line);
    // --8<-- [end:strtok]
    expect(n == 3 && strcmp(word[2], "/tmp") == 0 && strlen(line) == 2, "three words");
}
