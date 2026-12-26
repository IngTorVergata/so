// The same service with one process for all the clients and with one thread for each of them.
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "../common.h"

enum { CLIENTS = 3 };

static struct sockaddr_in address;
static int listening;

// --8<-- [start:servers]
static void *serve(void *arg) {
    int s = *(int *)arg;
    char c;
    free(arg);
    read(s, &c, 1);
    usleep(200000); // the work: 200 ms
    write(s, &c, 1);
    close(s);
    return NULL;
}

static void server(int concurrent) {
    pthread_t t;
    for (int i = 0; i < CLIENTS; i++) {
        int *s = malloc(sizeof *s); // one for each thread: a shared variable would be overwritten
        if (s == NULL || (*s = accept(listening, NULL, NULL)) == -1) {
            die("accept");
        }
        if (!concurrent) {
            serve(s); // iterative: the next client waits
        } else if (pthread_create(&t, NULL, serve, s) == 0) {
            pthread_detach(t); // nobody will join it
        } else {
            die("pthread_create");
        }
    }
}

// --8<-- [end:servers]

static void *client(void *arg) {
    char c = 'x';
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == -1 || connect(s, (struct sockaddr *)&address, sizeof address) == -1) {
        die("connect");
    }
    write(s, &c, 1);
    read(s, &c, 1);
    close(s);
    return arg;
}

// How long until every client has its answer.
static double measure(int concurrent) {
    struct timespec a, b;
    pthread_t t[CLIENTS];
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (int i = 0; i < CLIENTS; i++) {
        if (pthread_create(&t[i], NULL, client, NULL) != 0) {
            die("pthread_create");
        }
    }
    server(concurrent);
    for (int i = 0; i < CLIENTS; i++) {
        pthread_join(t[i], NULL);
    }
    clock_gettime(CLOCK_MONOTONIC, &b);
    return (double)(b.tv_sec - a.tv_sec) * 1e3 + (double)(b.tv_nsec - a.tv_nsec) / 1e6;
}

int main(void) {
    socklen_t length = sizeof address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    listening = socket(AF_INET, SOCK_STREAM, 0);
    if (listening == -1 || bind(listening, (struct sockaddr *)&address, sizeof address) == -1 ||
        listen(listening, CLIENTS) == -1) {
        die("listen");
    }
    getsockname(listening, (struct sockaddr *)&address, &length);
    double iterative = measure(0), concurrent = measure(1);
    printf("3 clients, one at a time:   %.0f ms\n", iterative);
    printf("3 clients, a thread each:   %.0f ms\n", concurrent);
    expect(iterative > 590 && concurrent < iterative, "waiting together");
}
