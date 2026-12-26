// System V message queue: whole messages, each with a type that the receiver can choose.
#include <errno.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>

#include "../common.h"

// --8<-- [start:queue]
typedef struct {
    long type; // mandatory first field, greater than 0
    char text[32];
} message_t;

static void post(int queue, long type, const char *text) {
    message_t m = {.type = type};
    snprintf(m.text, sizeof m.text, "%s", text);
    if (msgsnd(queue, &m, strlen(m.text) + 1, 0) == -1) { // the size does not include the type
        die("msgsnd");
    }
}

int main(void) {
    message_t m;
    int queue = msgget(IPC_PRIVATE, IPC_CREAT | 0600); // unrelated processes would agree on a key
    if (queue == -1) {
        die("msgget");
    }
    post(queue, 1, "first ordinary");
    post(queue, 1, "second ordinary");
    post(queue, 9, "urgent");

    msgrcv(queue, &m, sizeof m.text, 9, 0); // the oldest message of type 9
    printf("type 9: %s\n", m.text);
    expect(strcmp(m.text, "urgent") == 0, "type 9");
    msgrcv(queue, &m, sizeof m.text, 0, 0); // 0: the oldest, whatever its type
    printf("any:    %s\n", m.text);
    expect(strcmp(m.text, "first ordinary") == 0, "oldest");
    msgrcv(queue, &m, sizeof m.text, 1, 0);
    if (msgrcv(queue, &m, sizeof m.text, 0, IPC_NOWAIT) == -1 && errno == ENOMSG) {
        puts("empty queue: with IPC_NOWAIT the call does not block");
    }
    msgctl(queue, IPC_RMID, NULL); // otherwise it survives the process: see `ipcs -q`
}

// --8<-- [end:queue]
