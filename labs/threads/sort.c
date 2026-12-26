// One thread reads, another inserts in order; pthread_join keeps them from touching the array
// together.
#include <pthread.h>
#include <string.h>

#include "../common.h"

// --8<-- [start:sort]
static const char *sorted[16];
static int count;

static void *insert(void *arg) {
    const char *text = arg;
    int i = count++;
    for (; i > 0 && strcmp(sorted[i - 1], text) > 0; i--) {
        sorted[i] = sorted[i - 1];
    }
    sorted[i] = text;
    return NULL;
}

int main(void) {
    const char *input[] = {"pear", "apple", "plum", "fig"};
    pthread_t t;
    for (int i = 0; i < 4; i++) { // in a real program: a line from the keyboard
        if (i > 0) {
            pthread_join(t, NULL); // the previous insertion must be over
        }
        if (pthread_create(&t, NULL, insert, (void *)input[i]) != 0) {
            die("pthread_create");
        }
    }
    pthread_join(t, NULL);
    for (int i = 0; i < count; i++) {
        printf("%s ", sorted[i]);
    }
    printf("\n");
    // --8<-- [end:sort]
    expect(count == 4 && strcmp(sorted[0], "apple") == 0 && strcmp(sorted[3], "plum") == 0,
           "order");
}
