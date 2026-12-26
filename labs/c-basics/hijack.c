// An overflow that changes which code runs next: the idea behind the attack on the return address.
#include <string.h>

#include "../common.h"

// --8<-- [start:hijack]
typedef struct {
    char name[8];
    void (*next)(void); // like a return address: where the program will go
} request_t;

static int reached;

static void ordinary(void) {
    printf("ordinary user\n");
}

static void secret(void) {
    printf("secret function reached\n");
    reached = 1;
}

int main(void) {
    request_t r = {.name = "", .next = ordinary};
    r.next();

    char input[sizeof r]; // 8 bytes of filling, then an address
    void (*target)(void) = secret;
    memset(input, 'a', sizeof r.name);
    memcpy(input + sizeof r.name, &target, sizeof target);

    memcpy(&r, input, sizeof input); // a copy as long as the input, not as the field
    r.next();
    expect(reached, "control moved to the address in the input");
}

// --8<-- [end:hijack]
