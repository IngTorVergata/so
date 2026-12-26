// A copy without a limit writes over what comes after the buffer. Here both live in one struct, so
// that the effect is always the same and the compiler's defences do not step in.
#include <string.h>

#include "../common.h"

// --8<-- [start:overflow]
typedef struct {
    char name[8];
    char admin; // 0: ordinary user
} session_t;

// Like gets, strcpy or scanf("%s"): it stops at the end of the input, not at the end of the buffer.
static void unsafe_copy(char *to, const char *from) {
    while ((*to++ = *from++) != '\0') {
    }
}

int main(void) {
    // 9 characters and the final 0: two bytes too many. volatile: the compiler must not know the
    // text in advance, as with a real input, or GCC refuses the cut below.
    const char *volatile input = "aaaaaaaaX";

    union {
        session_t s;
        char bytes[sizeof(session_t) + 8]; // the room the extra bytes end up in
    } u = {.bytes = {0}};

    unsafe_copy(u.bytes, input);
    printf("unsafe copy: admin = %d\n", u.s.admin);
    expect(u.s.admin == 'X', "field overwritten");

    memset(&u, 0, sizeof u);
    // Never more than 8 bytes, final 0 included; it returns the length of the whole text.
    int needed = snprintf(u.s.name, sizeof u.s.name, "%s", input);
    printf("snprintf:    admin = %d, name = \"%s\"\n", u.s.admin, u.s.name);
    expect(u.s.admin == 0, "field intact");
    expect(needed == 9, "the cut can be noticed");
}

// --8<-- [end:overflow]
