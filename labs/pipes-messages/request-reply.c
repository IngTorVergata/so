// Client and server over message queues: every client says where it wants the answer.
#include <pthread.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:format]
typedef struct {
    long type;
    int reply_to; // the queue of the client: the server knows nothing else about it
    int number;
} request_t;

typedef struct {
    long type;
    int result;
} reply_t;

#define PAYLOAD(m) (sizeof(m) - sizeof(long)) // what msgsnd and msgrcv want: without the type
// --8<-- [end:format]

// --8<-- [start:server]
static void *answer(void *arg) { // one thread for every request
    request_t *r = arg;
    reply_t reply = {.type = 1, .result = r->number * r->number};
    msgsnd(r->reply_to, &reply, PAYLOAD(reply), 0);
    free(r);
    return NULL;
}

static void server(int queue, int requests) {
    pthread_t t[8];
    for (int i = 0; i < requests; i++) {
        request_t *r = malloc(sizeof *r); // its own copy: the next request must not overwrite it
        if (r == NULL || msgrcv(queue, r, PAYLOAD(*r), 0, 0) == -1 ||
            pthread_create(&t[i], NULL, answer, r) != 0) {
            die("server");
        }
    }
    for (int i = 0; i < requests; i++) {
        pthread_join(t[i], NULL);
    }
}

// --8<-- [end:server]

// --8<-- [start:client]
static int client(int queue, int number) {
    int mine = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    request_t r = {.type = 1, .reply_to = mine, .number = number};
    reply_t reply;
    if (mine == -1 || msgsnd(queue, &r, PAYLOAD(r), 0) == -1 ||
        msgrcv(mine, &reply, PAYLOAD(reply), 0, 0) == -1) { // waits for the answer
        die("client");
    }
    msgctl(mine, IPC_RMID, NULL);
    return reply.result;
}

// --8<-- [end:client]

int main(void) {
    int queue = msgget(IPC_PRIVATE, IPC_CREAT | 0600), status, good = 0;
    if (queue == -1) {
        die("msgget");
    }
    for (int i = 1; i <= 3; i++) {
        if (fork() == 0) {
            _exit(client(queue, 10 + i) == (10 + i) * (10 + i) ? 0 : 1);
        }
    }
    server(queue, 3);
    while (wait(&status) > 0) {
        good += WIFEXITED(status) && WEXITSTATUS(status) == 0;
    }
    msgctl(queue, IPC_RMID, NULL);
    printf("%d clients, each got the square of its own number\n", good);
    expect(good == 3, "answers");
}
