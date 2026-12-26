// The addresses of a program change at every start: a fixed address in an attack misses its target.
#include <stdint.h>
#include <string.h>

#include "../common.h"

int main(int argc, char *argv[]) {
    // --8<-- [start:aslr]
    if (argc > 1) { // started by the loop below
        int local;
        printf("main %p, stack %p\n", (void *)(uintptr_t)main, (void *)&local);
        return 0;
    }
    char command[512], line[3][64];
    snprintf(command, sizeof command, "'%s' child", argv[0]);
    for (int i = 0; i < 3; i++) {
        FILE *run = popen(command, "r"); // the same program, three times
        if (run == NULL || fgets(line[i], sizeof line[i], run) == NULL) {
            die("popen");
        }
        printf("%s", line[i]);
        pclose(run);
    }
    // --8<-- [end:aslr]
    printf("%s\n", strcmp(line[0], line[1]) ? "every run is different" : "no randomisation here");
}
