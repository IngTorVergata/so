// A concurrent TCP server on the loopback interface, with one child for every connection, and its
// clients.
#include <arpa/inet.h>
#include <ctype.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

#include "../common.h"

// --8<-- [start:serve]
// Echo in capital letters until the client closes its side.
static void serve(int s) {
    char buffer[64];
    ssize_t n;
    while ((n = read(s, buffer, sizeof buffer)) > 0) {
        for (ssize_t i = 0; i < n; i++) {
            buffer[i] = (char)toupper((unsigned char)buffer[i]);
        }
        write(s, buffer, (size_t)n);
    }
}

static void server(int listening, int clients) {
    for (int i = 0; i < clients; i++) {
        int s = accept(listening, NULL, NULL); // a new socket, connected to this client only
        if (s == -1) {
            die("accept");
        }
        pid_t pid = fork();
        if (pid == -1) {
            die("fork");
        }
        if (pid == 0) {
            close(listening);
            serve(s);
            _exit(0);
        }
        close(s); // the child has it: keeping it open would hide the end of the connection from the
                  // client
    }
    while (wait(NULL) > 0) {
    }
}

// --8<-- [end:serve]

// --8<-- [start:client]
static void client(in_port_t port, const char *text) {
    struct sockaddr_in to = {.sin_family = AF_INET, .sin_port = port}; // already in network order
    char answer[64] = {0};
    size_t got = 0;
    ssize_t n;
    int s = socket(AF_INET, SOCK_STREAM, 0);

    to.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // 127.0.0.1
    if (s == -1 || connect(s, (struct sockaddr *)&to, sizeof to) == -1) {
        die("connect");
    }
    write(s, text, strlen(text));
    shutdown(s, SHUT_WR); // nothing more to send, but we can still receive
    while ((n = read(s, answer + got, sizeof answer - 1 - got)) >
           0) { // a stream: it may come in pieces
        got += (size_t)n;
    }
    close(s);
    printf("%s -> %s\n", text, answer);
    expect(strlen(answer) == strlen(text) && answer[0] == toupper((unsigned char)text[0]), "echo");
}

// --8<-- [end:client]

int main(void) {
    // --8<-- [start:listen]
    struct sockaddr_in me = {.sin_family = AF_INET}; // port 0: the system chooses a free one
    socklen_t length = sizeof me;
    int listening = socket(AF_INET, SOCK_STREAM, 0);

    me.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // INADDR_ANY would accept from every interface
    if (listening == -1 || bind(listening, (struct sockaddr *)&me, sizeof me) == -1 ||
        listen(listening, 8) == -1) { // up to about 8 connections waiting for accept
        die("listen");
    }
    getsockname(listening, (struct sockaddr *)&me, &length); // which port did we get?
    // --8<-- [end:listen]
    printf("server on port %d\n", ntohs(me.sin_port));
    fflush(stdout);

    pid_t pid = fork();
    if (pid == -1) {
        die("fork");
    }
    if (pid == 0) {
        server(listening, 2);
        _exit(0);
    }
    close(listening);
    client(me.sin_port, "hello");
    client(me.sin_port, "world");
    waitpid(pid, NULL, 0);
}
