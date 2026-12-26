// Going past an array with the wrong type of pointer, and walking backwards from its end.
#include "../common.h"

int main(void) {
    // --8<-- [start:arrays]
    int a[5] = {1, 2, 3, 4, 5};
    char *end = (char *)a + sizeof a; // bytes: right after the last element
    int *same = a + 5;                // elements: the same address

    printf("same address: %s\n", (int *)end == same ? "yes" : "no");
    printf("a + sizeof a would be %zu elements ahead, not 5\n", sizeof a);
    for (int i = 1; i <= 5; i++) {
        printf("%d ", ((int *)end)[-i]); // *(end - i): negative indices are allowed
    }
    printf("\n");
    // --8<-- [end:arrays]
    expect((int *)end == same && same[-1] == 5, "end of the array");
}
