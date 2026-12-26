// What scanf returns, what it leaves behind, and how to limit what it writes.
#include <string.h>

#include "../common.h"

typedef struct {
    int id;
    float mark;
} exam_t;

int main(void) {
    FILE *in = tmpfile();
    if (in == NULL) {
        die("tmpfile");
    }
    fputs("7 28.5\nx12\nabcdefghij\n", in); // what the user types
    rewind(in);

    // --8<-- [start:scanf]
    exam_t e;
    int n = fscanf(in, "%d %f", &e.id, &e.mark); // the addresses of the fields
    printf("%d values: id %d, mark %.1f\n", n, e.id, e.mark);

    int x = 0;
    n = fscanf(in, "%d", &x); // the next character is an x
    printf("%d values: x is still %d\n", n, x);

    int c;
    while ((c = getc(in)) != '\n' && c != EOF) { // discard the rest of the line
    }
    char word[8];
    n = fscanf(in, "%7s", word); // at most 7 characters, plus the final 0
    printf("%d value: \"%s\", next character '%c'\n", n, word, getc(in));
    // --8<-- [end:scanf]
    expect(e.id == 7 && x == 0 && strcmp(word, "abcdefg") == 0, "values read");
    fclose(in);
}
